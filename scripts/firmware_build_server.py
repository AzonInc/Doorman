"""Firmware build service (test)

Builds a Doorman firmware from a set of options and offers it as a download
for a limited time. The documentation page guide/firmware/build-service talks
to this server.

Only options known to generate_firmware_yaml.py are accepted, a request never
carries YAML or other free text that ends up in the build.

Run it from a checkout of the repository with ESPHome installed:

    python scripts/firmware_build_server.py

Settings (environment variables):

    BUILD_BIND             Address to listen on (default 127.0.0.1)
    BUILD_PORT             Port (default 30003)
    BUILD_BRANCH           master, dev or local (default dev). master and dev build
                           like the CI (components from GitHub, packages from this
                           checkout), local also takes the components from this checkout.
    BUILD_RETENTION_HOURS  How long a finished build can be downloaded (default 24)
    BUILD_ALLOWED_ORIGINS  Comma separated origins for CORS (default http://localhost:8123)
    BUILD_PUBLIC_URL       URL of the documentation page, used for the link in the mail
    BUILD_MAX_QUEUE        Maximum number of waiting builds (default 10)
    BUILD_RATE_LIMIT       Build requests per client and hour (default 5)
    BUILD_TIMEOUT_MINUTES  Maximum duration of one build (default 30)
    BUILD_TRUST_PROXY      1 = take the client address from X-Forwarded-For
    ESPHOME_BIN            ESPHome executable (default esphome)
    SMTP_HOST, SMTP_PORT, SMTP_USER, SMTP_PASSWORD, SMTP_FROM
                           Mail notification. Without SMTP_HOST and SMTP_FROM the
                           service does not ask for a mail address.

Everything the service writes is in firmware/.build_service (not in git).
The build configuration has to be there, its includes are relative to it.
"""

import hashlib
import json
import os
import re
import secrets
import shutil
import smtplib
import subprocess
import sys
import threading
import time
from collections import deque
from email.message import EmailMessage
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import generate_firmware_yaml as generator  # noqa: E402

BIND = os.environ.get('BUILD_BIND', '127.0.0.1')
PORT = int(os.environ.get('BUILD_PORT', '30003'))
BRANCH = os.environ.get('BUILD_BRANCH', 'dev')
RETENTION = float(os.environ.get('BUILD_RETENTION_HOURS', '24')) * 3600
ALLOWED_ORIGINS = [o.strip() for o in os.environ.get('BUILD_ALLOWED_ORIGINS', 'http://localhost:8123').split(',') if o.strip()]
PUBLIC_URL = os.environ.get('BUILD_PUBLIC_URL', 'http://localhost:8123/guide/firmware/build-service')
MAX_QUEUE = int(os.environ.get('BUILD_MAX_QUEUE', '10'))
RATE_LIMIT = int(os.environ.get('BUILD_RATE_LIMIT', '5'))
TIMEOUT = float(os.environ.get('BUILD_TIMEOUT_MINUTES', '30')) * 60
TRUST_PROXY = os.environ.get('BUILD_TRUST_PROXY') == '1'
ESPHOME_BIN = os.environ.get('ESPHOME_BIN', 'esphome')
SMTP_HOST = os.environ.get('SMTP_HOST', '')
SMTP_PORT = int(os.environ.get('SMTP_PORT', '587'))
SMTP_USER = os.environ.get('SMTP_USER', '')
SMTP_PASSWORD = os.environ.get('SMTP_PASSWORD', '')
SMTP_FROM = os.environ.get('SMTP_FROM', '')
MAIL_ENABLED = bool(SMTP_HOST and SMTP_FROM)

if BRANCH not in ('master', 'dev', 'local'):
    raise SystemExit(f'BUILD_BRANCH must be master, dev or local, not {BRANCH!r}')

DATA_DIR = os.path.join(generator.FIRMWARE_DIR, '.build_service')
JOBS_DIR = os.path.join(DATA_DIR, 'jobs')
ARTIFACTS_DIR = os.path.join(DATA_DIR, 'artifacts')
BUILD_CONFIG = os.path.join(DATA_DIR, 'config.yaml')

# Files of a finished build that can be downloaded
ARTIFACT_FILES = {
    'firmware.factory.bin': 'application/octet-stream',
    'firmware.ota.bin': 'application/octet-stream',
}
OPTION_KEYS = ('bus', 'host', 'api_variant', 'firmware', 'audio_package')
EMAIL_PATTERN = re.compile(r'^[^@\s<>,;"\']+@[^@\s<>,;"\']+\.[^@\s<>,;"\']+$')
JOB_ID_PATTERN = re.compile(r'^[A-Za-z0-9_-]{16,40}$')

lock = threading.RLock()
jobs = {}        # job id -> job
builds = {}      # build key -> {'state': queued|building|done|failed, 'error': str}
queue = deque()  # build keys waiting for the worker
wakeup = threading.Event()
requests_by_client = {}


def log(message):
    print(time.strftime('%Y-%m-%d %H:%M:%S'), message, flush=True)


def source_hash():
    """Hash of everything a build is made from, so a changed checkout is built again"""
    digest = hashlib.sha256()
    roots = [os.path.join(generator.FIRMWARE_DIR, 'packages')]
    if BRANCH == 'local':
        roots.append(os.path.join(generator.ROOT_DIR, 'components'))
    for root in roots:
        for directory, directories, files in os.walk(root):
            directories[:] = sorted(d for d in directories if d != '__pycache__')
            for name in sorted(files):
                path = os.path.join(directory, name)
                digest.update(os.path.relpath(path, generator.ROOT_DIR).encode())
                with open(path, 'rb') as f:
                    digest.update(f.read())
    return digest.hexdigest()


def build_key(options):
    parts = [options[key] for key in OPTION_KEYS] + [BRANCH, source_hash()]
    return hashlib.sha256('|'.join(parts).encode()).hexdigest()[:24]


def generator_arguments(options):
    return dict(
        host=options['host'],
        api_variant=options['api_variant'],
        firmware=options['firmware'],
        bus=options['bus'],
        audio_package=options['audio_package'],
    )


def user_yaml(options):
    """Configuration for the user. It takes the packages from GitHub, so it builds anywhere."""
    branch = 'dev' if BRANCH == 'local' else BRANCH
    return generator.generate_yaml_content(branch=branch, factory=False, **generator_arguments(options)) + '\n'


def build_yaml(options):
    """Configuration the service builds, with the packages of this checkout"""
    if BRANCH == 'local':
        content = generator.generate_yaml_content(branch='local', factory=False, **generator_arguments(options))
        # No Wi-Fi credentials in a downloadable firmware, it is set up with the access point
        content = content.replace('\nwifi:\n  ssid: !secret wifi_ssid\n  password: !secret wifi_password\n', '')
        return content + '\n'
    return generator.generate_yaml_content(branch=BRANCH, factory=True, **generator_arguments(options)) + '\n'


def available_options():
    combinations = [
        [bus, host, api_variant, firmware, audio_package]
        for bus in generator.BUSES
        for host in generator.HOST_ARCHITECTURES
        for api_variant in generator.API_VARIANTS
        for firmware in generator.FIRMWARES
        for audio_package in generator.AUDIO_PACKAGES
        if generator.is_valid_combination(bus, host, api_variant, firmware, audio_package)
    ]
    return {
        'combinations': combinations,
        'audio_host': generator.AUDIO_HOST,
        'default_audio_package': generator.DEFAULT_AUDIO_PACKAGE,
        'mail': MAIL_ENABLED,
        'retention_hours': RETENTION / 3600,
        'branch': BRANCH,
    }


def job_path(job_id):
    return os.path.join(JOBS_DIR, job_id + '.json')


def save_job(job):
    temporary = job_path(job['id']) + '.tmp'
    with open(temporary, 'w', encoding='utf-8') as f:
        json.dump(job, f)
    os.replace(temporary, job_path(job['id']))


def artifact_dir(key):
    return os.path.join(ARTIFACTS_DIR, key)


def has_artifacts(key):
    return all(os.path.isfile(os.path.join(artifact_dir(key), name)) for name in ARTIFACT_FILES)


def enqueue(key):
    """Queues a build unless it is finished, waiting or running already. Needs the lock."""
    if has_artifacts(key):
        builds[key] = {'state': 'done', 'error': ''}
    elif key not in builds or builds[key]['state'] == 'failed':
        builds[key] = {'state': 'queued', 'error': ''}
        queue.append(key)
        wakeup.set()


def finish_jobs(key):
    """Sets the end and expiry time of the jobs of a build and sends the mails"""
    with lock:
        state = builds[key]['state']
        finished = [job for job in jobs.values() if job['key'] == key and not job.get('finished')]
        for job in finished:
            job['finished'] = time.time()
            job['expires'] = job['finished'] + RETENTION
            email = job.pop('email', None)
            save_job(job)
            if email:
                threading.Thread(target=send_mail, args=(email, dict(job), state), daemon=True).start()


def send_mail(email, job, state):
    german = job.get('lang') == 'de'
    link = f"{PUBLIC_URL}?build={job['id']}"
    hours = round(RETENTION / 3600)
    if state == 'done':
        subject = 'Deine Doorman Firmware ist fertig' if german else 'Your Doorman firmware is ready'
        body = (
            f'Deine Firmware wurde gebaut. Du kannst sie und die passende YAML-Konfiguration {hours} Stunden lang hier herunterladen:\n\n{link}\n'
            if german else
            f'Your firmware was built. You can download it and the matching YAML configuration for {hours} hours here:\n\n{link}\n'
        )
    else:
        subject = 'Deine Doorman Firmware konnte nicht gebaut werden' if german else 'Your Doorman firmware could not be built'
        body = (
            f'Der Build ist fehlgeschlagen. Details und die YAML-Konfiguration findest du hier:\n\n{link}\n'
            if german else
            f'The build failed. You find details and the YAML configuration here:\n\n{link}\n'
        )
    message = EmailMessage()
    message['Subject'] = subject
    message['From'] = SMTP_FROM
    message['To'] = email
    message.set_content(body)
    try:
        with smtplib.SMTP(SMTP_HOST, SMTP_PORT, timeout=30) as smtp:
            smtp.starttls()
            if SMTP_USER:
                smtp.login(SMTP_USER, SMTP_PASSWORD)
            smtp.send_message(message)
        log(f"Mail sent for build {job['key']}")
    except Exception as error:  # the build is still available on the page
        log(f"Mail for build {job['key']} failed: {error}")


def run_build(key, options):
    """Builds one firmware. Returns an error text, empty if it worked."""
    target = artifact_dir(key)
    os.makedirs(target, exist_ok=True)
    with open(BUILD_CONFIG, 'w', encoding='utf-8', newline='\n') as f:
        f.write(build_yaml(options))
    log_path = os.path.join(target, 'build.log')
    try:
        with open(log_path, 'w', encoding='utf-8', errors='replace') as build_log:
            process = subprocess.Popen(
                [ESPHOME_BIN, 'compile', os.path.basename(BUILD_CONFIG)],
                cwd=DATA_DIR, stdout=build_log, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL,
            )
            try:
                code = process.wait(timeout=TIMEOUT)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait()
                return 'The build took too long and was stopped.'
    except OSError as error:
        log(f'Could not start ESPHome: {error}')
        return 'The build could not be started.'
    if code != 0:
        return 'The build failed.'

    # Platform and framework decide where the build puts the images
    found = {}
    for directory, _, files in os.walk(os.path.join(DATA_DIR, '.esphome', 'build')):
        for name in ARTIFACT_FILES:
            if name in files:
                path = os.path.join(directory, name)
                if name not in found or os.path.getmtime(path) > os.path.getmtime(found[name]):
                    found[name] = path
    if len(found) != len(ARTIFACT_FILES):
        return 'The build did not produce the firmware files.'
    for name, path in found.items():
        shutil.copyfile(path, os.path.join(target, name + '.tmp'))
    for name in found:
        os.replace(os.path.join(target, name + '.tmp'), os.path.join(target, name))
    return ''


def worker():
    while True:
        wakeup.wait()
        with lock:
            if not queue:
                wakeup.clear()
                continue
            key = queue.popleft()
            options = next((job['options'] for job in jobs.values() if job['key'] == key), None)
            if options is None:  # all jobs of this build expired while it was waiting
                builds.pop(key, None)
                continue
            builds[key]['state'] = 'building'
        log(f'Build {key} started: {options}')
        started = time.time()
        try:
            error = run_build(key, options)
        except Exception as exception:
            log(f'Build {key} crashed: {exception!r}')
            error = 'The build failed.'
        with lock:
            builds[key] = {'state': 'failed' if error else 'done', 'error': error}
        log(f"Build {key} {'failed: ' + error if error else 'finished'} after {round(time.time() - started)} s")
        finish_jobs(key)


def cleanup():
    """Removes expired jobs and the builds nobody refers to any more"""
    while True:
        time.sleep(300)
        now = time.time()
        with lock:
            for job_id in [job_id for job_id, job in jobs.items() if job.get('expires') and job['expires'] < now]:
                del jobs[job_id]
                try:
                    os.remove(job_path(job_id))
                except OSError:
                    pass
            used = {job['key'] for job in jobs.values()}
            for key in os.listdir(ARTIFACTS_DIR):
                if key not in used and builds.get(key, {}).get('state') != 'building':
                    shutil.rmtree(artifact_dir(key), ignore_errors=True)
                    builds.pop(key, None)
            for client in [client for client, times in requests_by_client.items() if not times or times[-1] < now - 3600]:
                del requests_by_client[client]


def load_jobs():
    """Continues after a restart: finished builds stay available, the others are built again"""
    for name in os.listdir(JOBS_DIR):
        if not name.endswith('.json'):
            continue
        try:
            with open(os.path.join(JOBS_DIR, name), encoding='utf-8') as f:
                job = json.load(f)
        except (OSError, ValueError):
            continue
        jobs[job['id']] = job
    for job in jobs.values():
        if job.get('finished'):
            builds.setdefault(job['key'], {
                'state': 'done' if has_artifacts(job['key']) else 'failed',
                'error': '' if has_artifacts(job['key']) else 'The build failed.',
            })
        else:
            enqueue(job['key'])
    for key in [key for key, build in builds.items() if build['state'] == 'done']:
        finish_jobs(key)


def log_tail(key, lines=40):
    try:
        with open(os.path.join(artifact_dir(key), 'build.log'), encoding='utf-8', errors='replace') as f:
            return ''.join(f.readlines()[-lines:])
    except OSError:
        return ''


def job_status(job):
    with lock:
        build = builds.get(job['key'], {'state': 'failed', 'error': 'The build failed.'})
        state = build['state']
        status = {
            'id': job['id'],
            'status': state,
            'options': job['options'],
            'created': job['created'],
            'finished': job.get('finished'),
            'expires': job.get('expires'),
            'yaml': user_yaml(job['options']),
            'files': sorted(ARTIFACT_FILES) + ['manifest.json'] if state == 'done' else [],
        }
        if state == 'queued':
            # Builds before this one, including the running one
            status['position'] = list(queue).index(job['key']) + (1 if any(b['state'] == 'building' for b in builds.values()) else 0)
        if state == 'failed':
            status['error'] = build['error']
            status['log'] = log_tail(job['key'])
    return status


class Handler(BaseHTTPRequestHandler):
    server_version = 'DoormanBuildService'
    protocol_version = 'HTTP/1.1'

    def log_message(self, format, *args):
        pass

    def client(self):
        if TRUST_PROXY and self.headers.get('X-Forwarded-For'):
            return self.headers['X-Forwarded-For'].split(',')[0].strip()
        return self.client_address[0]

    def cors_headers(self):
        origin = self.headers.get('Origin')
        if origin in ALLOWED_ORIGINS:
            self.send_header('Access-Control-Allow-Origin', origin)
            self.send_header('Vary', 'Origin')
            self.send_header('Access-Control-Allow-Methods', 'GET, POST, OPTIONS')
            self.send_header('Access-Control-Allow-Headers', 'Content-Type')
            self.send_header('Access-Control-Expose-Headers', 'Content-Disposition')

    def send_bytes(self, code, body, content_type, filename=None):
        self.send_response(code)
        self.send_header('Content-Type', content_type)
        self.send_header('Content-Length', str(len(body)))
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Content-Type-Options', 'nosniff')
        if filename:
            self.send_header('Content-Disposition', f'attachment; filename="{filename}"')
        self.cors_headers()
        self.end_headers()
        if self.command != 'HEAD':
            self.wfile.write(body)

    def send_json(self, code, data):
        self.send_bytes(code, json.dumps(data).encode(), 'application/json')

    def send_error_json(self, code, message):
        self.send_json(code, {'error': message})

    def do_OPTIONS(self):
        self.send_response(204)
        self.send_header('Content-Length', '0')
        self.cors_headers()
        self.end_headers()

    def do_GET(self):
        path = self.path.split('?', 1)[0].rstrip('/')
        if path == '/options':
            return self.send_json(200, available_options())

        parts = path.split('/')
        if len(parts) in (3, 4) and parts[1] == 'builds' and JOB_ID_PATTERN.match(parts[2]):
            with lock:
                job = jobs.get(parts[2])
                if job and job.get('expires') and job['expires'] < time.time():
                    job = None
            if job is None:
                return self.send_error_json(404, 'This build does not exist or has expired.')
            if len(parts) == 3:
                return self.send_json(200, job_status(job))

            name = parts[3]
            file_base = generator.get_config_name(job['options']['host'], job['options']['api_variant'], job['options']['firmware'], 'dev' if BRANCH == 'local' else BRANCH, False, job['options']['bus'])
            if job['options']['audio_package'] != generator.DEFAULT_AUDIO_PACKAGE:
                file_base += '.' + job['options']['audio_package']
            if name == 'config.yaml':
                return self.send_bytes(200, user_yaml(job['options']).encode(), 'text/yaml; charset=utf-8', file_base + '.yaml')
            with lock:
                done = builds.get(job['key'], {}).get('state') == 'done'
            if name == 'manifest.json' and done:
                # For ESP Web Tools, to flash the firmware from the browser with Web Serial
                return self.send_json(200, {
                    'name': 'Doorman Firmware',
                    'version': 'custom',
                    'new_install_prompt_erase': True,
                    'builds': [{
                        'chipFamily': 'ESP32' if job['options']['host'] == 'esp32' else 'ESP32-S3',
                        'parts': [{'path': 'firmware.factory.bin', 'offset': 0}],
                    }],
                })
            if name in ARTIFACT_FILES:
                if done:
                    try:
                        with open(os.path.join(artifact_dir(job['key']), name), 'rb') as f:
                            body = f.read()
                    except OSError:
                        return self.send_error_json(404, 'This file is not available.')
                    return self.send_bytes(200, body, ARTIFACT_FILES[name], file_base + name[len('firmware'):])
        self.send_error_json(404, 'Not found.')

    do_HEAD = do_GET

    def do_POST(self):
        if self.path.split('?', 1)[0].rstrip('/') != '/builds':
            return self.send_error_json(404, 'Not found.')
        # Other websites must not start builds in the name of their visitors
        origin = self.headers.get('Origin')
        if (origin and origin not in ALLOWED_ORIGINS) or self.headers.get('Content-Type', '').split(';')[0].strip() != 'application/json':
            self.close_connection = True
            return self.send_error_json(403, 'Invalid request.')
        try:
            length = int(self.headers.get('Content-Length', '0'))
        except ValueError:
            length = -1
        if not 0 < length <= 4096:
            self.close_connection = True
            return self.send_error_json(400, 'Invalid request.')
        try:
            data = json.loads(self.rfile.read(length))
        except ValueError:
            data = None
        if not isinstance(data, dict):
            return self.send_error_json(400, 'Invalid request.')

        options = {key: data.get(key) for key in OPTION_KEYS}
        if not all(isinstance(value, str) for value in options.values()) or not generator.is_valid_combination(
            options['bus'], options['host'], options['api_variant'], options['firmware'], options['audio_package']
        ):
            return self.send_error_json(400, 'This combination of options is not available.')

        email = data.get('email') or None
        if email is not None:
            if not MAIL_ENABLED:
                email = None
            elif not isinstance(email, str) or len(email) > 254 or not EMAIL_PATTERN.match(email):
                return self.send_error_json(400, 'The mail address is not valid.')

        now = time.time()
        with lock:
            times = requests_by_client.setdefault(self.client(), deque())
            while times and times[0] < now - 3600:
                times.popleft()
            if len(times) >= RATE_LIMIT:
                return self.send_error_json(429, 'Too many builds requested. Please try again later.')

            key = build_key(options)
            needs_build = not has_artifacts(key) and builds.get(key, {}).get('state') not in ('queued', 'building')
            if needs_build and len(queue) >= MAX_QUEUE:
                return self.send_error_json(503, 'Too many builds are waiting. Please try again later.')
            times.append(now)

            job = {
                'id': secrets.token_urlsafe(18),
                'key': key,
                'options': options,
                'created': now,
                'lang': 'de' if data.get('lang') == 'de' else 'en',
            }
            if email:
                job['email'] = email
            jobs[job['id']] = job
            save_job(job)
            enqueue(key)
            finished = builds[key]['state'] == 'done'
        if finished:
            finish_jobs(key)
        self.send_json(201, job_status(job))


def main():
    os.makedirs(JOBS_DIR, exist_ok=True)
    os.makedirs(ARTIFACTS_DIR, exist_ok=True)
    with lock:
        load_jobs()
    threading.Thread(target=worker, daemon=True).start()
    threading.Thread(target=cleanup, daemon=True).start()
    server = ThreadingHTTPServer((BIND, PORT), Handler)
    server.daemon_threads = True
    log(f'Firmware build service on http://{BIND}:{PORT}, branch {BRANCH}, mail {"on" if MAIL_ENABLED else "off"}')
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == '__main__':
    main()
