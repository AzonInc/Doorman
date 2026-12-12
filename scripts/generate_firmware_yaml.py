import argparse
import json
import os
import re
from itertools import product

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)
FIRMWARE_DIR = os.path.join(ROOT_DIR, 'firmware')

def get_host_architectures():
    """Get host architectures from firmware/packages/host directory"""
    hosts_dir = os.path.join(FIRMWARE_DIR, 'packages', 'host')
    if not os.path.exists(hosts_dir):
        raise FileNotFoundError(f"Hosts directory not found: {hosts_dir}")
    
    hosts = []
    for file in os.listdir(hosts_dir):
        if file.endswith('.yaml'):
            # Remove .yaml extension
            host = os.path.splitext(file)[0]
            hosts.append(host)
    
    if not hosts:
        raise ValueError("No host configuration files found in firmware/packages/host directory")
    
    return sorted(hosts)  # Sort for consistent order

# Supported bus systems.
# To add a bus, create firmware/packages/base/<bus>.yaml (and optionally
# api/<api>.<bus>.yaml, see API_PACKAGES) and add an entry here.
#   name:         Display name used in the file header
#   packages:     Optional, uses the package files of another bus (with other substitutions)
#   substitutions: Optional, additional substitutions of the generated configurations
#   prefix:       True adds the bus to the file name: <host>.<bus>.<api>.<firmware>.<branch>.yaml
#                 TC:BUS has no prefix to keep the existing file names.
#   hosts:        Supported host platforms (None = all)
#   api_variants: Supported API variants
#   firmwares:    Supported firmware types
#   factory:      Generate factory configurations (used by the CI builds)
BUSES = {
    'tc-bus': {
        'name': 'TC:BUS',
        'prefix': False,
        'hosts': None,
        'api_variants': ['ha', 'mqtt', 'homekit', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
        'factory': True,
        # Has an apartment_doorbell binary sensor (needed for Ring To Open with Nuki)
        'apartment_doorbell': True,
    },
    'scs-bus': {
        'name': 'SCS:BUS',
        'prefix': True,
        # Core Board 2.3.x+
        'hosts': ['doorman-s3-rev2', 'doorman-s3-rev2-audio'],
        'api_variants': ['ha', 'mqtt', 'homekit', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
        'factory': True,
        # Has an apartment_doorbell binary sensor (needed for Ring To Open with Nuki)
        'apartment_doorbell': False,
    },
    'siedle-in-home-bus': {
        'name': 'SIEDLE:IN-HOME-BUS',
        'prefix': True,
        # Core Board 2.1.0+
        'hosts': ['doorman-s3-rev2', 'doorman-s3-rev2-audio'],
        'api_variants': ['ha', 'mqtt', 'homekit', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
        'factory': True,
        # Has an apartment_doorbell binary sensor (needed for Ring To Open with Nuki)
        'apartment_doorbell': False,
    },
    'siedle-1n': {
        'name': 'SIEDLE:1+n',
        'prefix': True,
        # Core Board 2.3.x+
        'hosts': ['doorman-s3-rev2', 'doorman-s3-rev2-audio'],
        'api_variants': ['ha', 'mqtt', 'homekit', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
        'factory': True,
        # Has an apartment_doorbell binary sensor (needed for Ring To Open with Nuki)
        'apartment_doorbell': True,
    },
    'siedle-6n': {
        'name': 'SIEDLE:6+n',
        'prefix': True,
        # Uses the packages of 1+n with other defaults: the door call is 12 V AC
        # on terminal 7 against c, the line is at 0 V while idle
        'packages': 'siedle-1n',
        'substitutions': {
            'siedle_system_name': 'SIEDLE:6+n',
            'siedle_idle_voltage': '3V',
            'siedle_call_voltage': '8V',
            'siedle_hold_time': '100ms',
            'siedle_update_interval': '3ms',
            # Storey call input, see base/siedle-6n.yaml
            'siedle_et_source': 'et_detect_analog',
        },
        # Core Board 2.3.x+
        'hosts': ['doorman-s3-rev2', 'doorman-s3-rev2-audio'],
        'api_variants': ['ha', 'mqtt', 'homekit', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
        'factory': True,
        # Has an apartment_doorbell binary sensor (needed for Ring To Open with Nuki)
        'apartment_doorbell': True,
    },
}

DEFAULT_BUS = 'tc-bus'

# Boards that do not get every firmware.
#   name:         Name of the device, instead of Doorman S3 or Doorman
#   basic:        True for the basic firmware: system, network, updates and the smart home
#                 connection, without bus and intercom functions
#   buses:        The systems the board is offered with (None = as the bus allows)
#   api_variants: Supported API variants (None = all)
#   firmwares:    Supported firmware types (None = all)
HOSTS = {
    # Plug-in gateway for the Smart Slot of TCS and Koch indoor stations
    'doorman-ffi': {
        'name': 'Doorman FFI',
        'basic': True,
        'buses': ['tc-bus'],
        # HomeKit has nothing to show without the bus
        'api_variants': ['ha', 'mqtt', 'custom'],
        'firmwares': ['standard', 'nuki-bridge'],
    },
}

# Base package of every API variant
API_PACKAGES = {
    'ha': 'api/homeassistant.yaml',
    'mqtt': 'api/mqtt.yaml',
    'homekit': 'api/homekit.yaml',
    'custom': 'api/custom.yaml',
}

# Packages for the audio extension board (host doorman-s3-rev2-audio).
# The generated configurations use DEFAULT_AUDIO_PACKAGE, the others can be
# selected with the firmware build service, which calls this script (see cli).
#   path:         Package file
#   api_variants: Supported API variants (None = all)
#   buses:        Supported bus package sets (None = all)
#   available:    Optional, False keeps a package out of the build service
AUDIO_HOST = 'doorman-s3-rev2-audio'
AUDIO_PACKAGES = {
    'audio': {
        'name': 'Audio',
        'path': 'extension_boards/audio.yaml',
        'api_variants': None,
        'buses': None,
    },
    'intercom': {
        'name': 'Intercom',
        'path': 'extension_boards/audio-intercom.yaml',
        # Uses the intercom API of Home Assistant and TC:BUS telegrams
        'api_variants': ['ha'],
        'buses': ['tc-bus'],
        # Does not build at the moment, its external components are no longer
        # where the package expects them
        'available': False,
    },
    'assist': {
        'name': 'Assist',
        'path': 'extension_boards/audio-assist.yaml',
        # The voice assistant needs the Home Assistant API
        'api_variants': ['ha'],
        'buses': None,
    },
}
DEFAULT_AUDIO_PACKAGE = 'audio'

# Own values of a firmware built on request (firmware build service). The generated
# configurations of the repository never have them.
#   group:        Where the build service shows the value
#   secret:       Only written into the configuration the firmware is built from. The
#                 configuration for the user refers to secrets.yaml instead.
#   min, max:     Allowed length
#   pattern:      Optional regular expression the whole value has to match
#   api_variants: Optional, the value only exists with these API variants
#   requires:     Optional, another value that has to be set as well
CUSTOM_VALUES = {
    'name': {'group': 'device', 'min': 1, 'max': 31, 'pattern': r'[a-z0-9]([a-z0-9-]*[a-z0-9])?'},
    # The access point is called "<friendly name> Setup" and a network name has 32 characters at most
    'friendly_name': {'group': 'device', 'min': 1, 'max': 26},
    'ap_password': {'group': 'device', 'min': 8, 'max': 63, 'secret': True},
    'wifi_ssid': {'group': 'wifi', 'min': 1, 'max': 32},
    'wifi_password': {'group': 'wifi', 'min': 8, 'max': 63, 'secret': True, 'requires': 'wifi_ssid'},
    'mqtt_broker_address': {'group': 'mqtt', 'min': 1, 'max': 30, 'api_variants': ['mqtt']},
    'mqtt_broker_port': {'group': 'mqtt', 'min': 1, 'max': 5, 'pattern': r'[1-9][0-9]{0,4}', 'api_variants': ['mqtt'], 'requires': 'mqtt_broker_address'},
    'mqtt_broker_username': {'group': 'mqtt', 'min': 1, 'max': 30, 'api_variants': ['mqtt'], 'requires': 'mqtt_broker_address'},
    'mqtt_broker_password': {'group': 'mqtt', 'min': 1, 'max': 45, 'secret': True, 'api_variants': ['mqtt'], 'requires': 'mqtt_broker_username'},
}

def validate_values(values, api_variant):
    """Checks the own values of a firmware. Empty ones are dropped, a problem raises a ValueError."""
    result = {}
    for key, value in (values or {}).items():
        spec = CUSTOM_VALUES.get(key)
        if spec is None or ('api_variants' in spec and api_variant not in spec['api_variants']):
            raise ValueError(f'{key}: this value is not available')
        if not isinstance(value, str):
            raise ValueError(f'{key}: has to be a text')
        if value == '':
            continue
        # ESPHome reads $ as the start of a substitution, and a value is a single line
        if '$' in value or any(ord(char) < 32 or ord(char) == 127 for char in value) or value != value.strip():
            raise ValueError(f'{key}: must not contain $, line breaks or spaces at the ends')
        if not spec['min'] <= len(value) <= spec['max']:
            raise ValueError(f'{key}: has to have {spec["min"]} to {spec["max"]} characters')
        if 'pattern' in spec and not re.fullmatch(spec['pattern'], value):
            raise ValueError(f'{key}: has an invalid format')
        result[key] = value
    for key in result:
        required = CUSTOM_VALUES[key].get('requires')
        if required and required not in result:
            raise ValueError(f'{key}: needs {required} as well')
    if 'mqtt_broker_port' in result and int(result['mqtt_broker_port']) > 65535:
        raise ValueError('mqtt_broker_port: has to be 65535 at most')
    return result

def yaml_text(value):
    """A text as a YAML scalar in double quotes, with everything escaped"""
    return json.dumps(value, ensure_ascii=False)

def get_bus_api_package(api_variant, bus):
    """Bus specific part of an API package, e.g. api/homeassistant.scs-bus.yaml (None if there is none)"""
    base, ext = os.path.splitext(API_PACKAGES[api_variant])
    path = f'{base}.{bus}{ext}'
    return path if os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', path)) else None

def get_packages(host, api_variant, firmware, branch, factory=False, bus=DEFAULT_BUS, audio_package=DEFAULT_AUDIO_PACKAGE):
    # Define packages in exact order with their conditions
    has_psram = host in [
        'esp32-s2',
        'esp32-s3',
        'esp32-s3-quad',
        'doorman-s3',
        'doorman-s3-quad',
        'doorman-s3-rev2',
        'doorman-s3-rev2-audio',
        'doorman-ffi'
    ]

    is_doorman_s3 = "doorman-s3" in host
    is_doorman_s3_rev_2 = "doorman-s3-rev2" in host
    is_ffi = host == 'doorman-ffi'
    # Without bus and intercom functions
    is_basic = HOSTS.get(host, {}).get('basic', False)

    # A bus can use the package files of another bus, with its own additions (base/<bus>.yaml)
    variant_bus = bus
    bus = BUSES[bus].get('packages', bus)
    bus_variant_package = f'base/{variant_bus}.yaml'
    has_bus_variant_package = variant_bus != bus and os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_variant_package))

    # Packages that only work with the TC:BUS components
    is_tc_bus = bus == 'tc-bus'
    bus_key = bus.replace('-', '_')
    bus_api_package = get_bus_api_package(api_variant, bus)
    # Relay modes (common/relay.<bus>.yaml, if it exists)
    bus_relay_package = f'common/relay.{bus}.yaml'
    has_bus_relay_package = os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_relay_package))
    # Pattern events of bus specific entities (pattern_events/pattern-events.<bus>.yaml, if it exists)
    bus_pattern_package = f'pattern_events/pattern-events.{bus}.yaml'
    has_bus_pattern_package = os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_pattern_package))
    # Ring to open of bus specific doors (ring_to_open/ring-to-open.<bus>.yaml, if it exists)
    bus_rto_package = f'ring_to_open/ring-to-open.{bus}.yaml'
    has_bus_rto_package = os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_rto_package))
    # Debug tools of the bus (debug/debug-utilities.<bus>.yaml, if it exists)
    bus_debug_package = f'debug/debug-utilities.{bus}.yaml'
    has_bus_debug_package = os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_debug_package))
    # Setup mode (bus_devices/interactive-setup.<bus>.yaml, if it exists)
    bus_setup_package = f'bus_devices/interactive-setup.{bus}.yaml'
    has_bus_setup_package = os.path.exists(os.path.join(FIRMWARE_DIR, 'packages', bus_setup_package))

    packages_config = [
        # Setup Hardware
        
        ## RGB Status LED
        ('rgb_status_led', 'common/rgb-status-led.yaml', not is_ffi),
        ### The Doorman FFI has a single LED
        ('status_led', 'common/status-led.doorman-ffi.yaml', is_ffi),

        ## Solid State Relay
        ('solid_state_relay', 'common/relay.yaml', is_doorman_s3),
        (f'solid_state_relay_{bus_key}', bus_relay_package, is_doorman_s3 and has_bus_relay_package),

        ## Extension Board Connector (Doorman S3 rev 2.x.x)
        ### Basic configuration
        ('extension_board', 'extension_boards/common.yaml', is_doorman_s3_rev_2),
        ### Audio Extension Board
        ### See AUDIO_PACKAGES for the alternatives
        ('extension_board_audio', AUDIO_PACKAGES[audio_package]['path'], host == AUDIO_HOST),


        # Setup Software

        ## External Components
        ('external_components', 'common/external-components.yaml', branch != 'local'),
        ('external_components', 'common/external-components.local.yaml', branch == 'local'),
        
        ## Doorman Base
        ### System and what the board has on top of it. The system itself (base/system.common.yaml)
        ### is part of both.
        ('system', 'base/system.yaml', not is_ffi),
        ('system', 'base/system.doorman-ffi.yaml', is_ffi),
        ### Bus specific base
        ('base', f'base/{bus}.yaml', not is_basic),
        (f'base_{variant_bus.replace("-", "_")}', bus_variant_package, has_bus_variant_package and not is_basic),

        ## WiFi
        ('wifi', 'common/wifi.yaml', True),
        ('wifi_psram', 'common/wifi.psram.yaml', has_psram),

        ## OTA
        ### ESPHome
        ('ota_esphome', 'ota/esphome.yaml', True),
        ### HTTP OTA for factory config
        ### Not with another audio package, the update would replace it with the released firmware
        ('ota_http', 'ota/http.yaml', factory and audio_package == DEFAULT_AUDIO_PACKAGE),

        ## API integration
        ### Bus independent part
        ('api', API_PACKAGES[api_variant], True),
        ### Bus specific part (api/<api>.<bus>.yaml, if it exists)
        (f'api_{bus_key}', bus_api_package, bus_api_package is not None and not is_basic),

        ## Improv BLE
        ## Removed due to memory contraints in combination with audio
        #('bluedroid_ble', 'common/bluedroid-ble.yaml', True),
        #('bluedroid_ble_psram', 'common/bluedroid-ble.psram.yaml', has_psram),
        ## Disable BLE while connected to Wi-Fi (Nuki Bridge needs BLE all the time)
        ## Needs to be here in order to not block on_connect due to the 5s delay
        ## DO NOT MOVE
        #('bluedroid_ble_disable', 'common/bluedroid-ble.disable.yaml', firmware != 'nuki-bridge'),

        ## Debug utilities
        ('debug_utilities', 'debug/debug-utilities.yaml', branch == 'dev' or branch == 'local'),
        (f'debug_utilities_{bus_key}', bus_debug_package, has_bus_debug_package and not is_basic and (branch == 'dev' or branch == 'local')),
        ('debug_component', 'debug/debug-component.yaml', branch == 'dev' or branch == 'local'),
        #('debug_component_psram', 'debug/debug-component.psram.yaml', (branch == 'dev' or branch == 'local') and has_psram),

        ## Other features
        ## None of them in a basic firmware, they need the bus
        ('pattern_events', 'pattern_events/pattern-events.yaml', not is_basic),
        (f'pattern_events_{bus_key}', bus_pattern_package, has_bus_pattern_package and not is_basic),
        ## TC:BUS only for now
        ('ring_to_open', 'ring_to_open/ring-to-open.yaml', not is_basic),
        (f'ring_to_open_{bus_key}', bus_rto_package, has_bus_rto_package and not is_basic),
        ('ring_to_open_homekit', 'ring_to_open/ring-to-open.homekit.yaml', api_variant == 'homekit' and not is_basic),
        ('ring_to_open_nuki', 'ring_to_open/ring-to-open-nuki.yaml', BUSES[bus]['apartment_doorbell'] and firmware == 'nuki-bridge' and not is_basic),
        ('indoor_station_settings', 'bus_devices/indoor-station-settings.yaml', is_tc_bus and not is_basic),
        ('addon_nuki_bridge', 'nuki/nuki-bridge.yaml', firmware == 'nuki-bridge'),
        ('interactive_setup', bus_setup_package, has_bus_setup_package and not is_basic),
        
        ## Add outdoor station for local tests
        ('outdoor_station', 'bus_devices/outdoor-station.yaml', is_tc_bus and branch == 'dev' and not is_basic),
        
        ## Experimental Features
        ### Virtual devices
        #('virtual_indoor_station', 'bus_devices/virtual-indoor-station.yaml', branch == 'local'),
        ('virtual_outdoor_station', 'bus_devices/virtual-outdoor-station.yaml', is_tc_bus and branch == 'local' and not is_basic),
        ### Configo component for serial interface
        # ('configo', 'serial_interface/configo.yaml', branch == 'local'),
    ]
    
    return [(name, path) for name, path, condition in packages_config if condition]

def get_config_name(host, api_variant, firmware, branch, factory=False, bus=DEFAULT_BUS):
    """File name without extension. Buses with a prefix add their name after the host."""
    bus_part = f'.{bus}' if BUSES[bus]['prefix'] else ''
    factory_suffix = '.factory' if factory else ''
    return f'{host}{bus_part}.{api_variant}.{firmware}.{branch}{factory_suffix}'

def generate_yaml_content(host, api_variant, firmware, branch, factory=False, bus=DEFAULT_BUS, audio_package=DEFAULT_AUDIO_PACKAGE, values=None):
    bus_config = BUSES[bus]
    values = validate_values(values, api_variant)

    def custom(key, secret_name=None):
        """An own value for the configuration. Secrets are only written out in the configuration that is built."""
        if CUSTOM_VALUES[key].get('secret') and not factory:
            return f'!secret {secret_name or key}'
        return yaml_text(values[key])

    api_variant_desc = {
        "ha": "Home Assistant",
        "mqtt": "MQTT",
        "homekit": "HomeKit",
    }.get(api_variant, "Custom")
    
    is_doorman_s3 = "doorman-s3" in host
    host_config = HOSTS.get(host, {})
    # Doorman S3, Doorman FFI or Doorman for the generic boards
    board_name = host_config.get('name', 'Doorman S3' if is_doorman_s3 else 'Doorman')
    board_key = board_name.lower().replace(' ', '-')

    if branch == "local":
        device_name = f"{board_key}-local-dev"
        device_friendly_name = f"{board_name} (Development)"
    else:
        device_name = board_key
        device_friendly_name = board_name

    content = [
        f'# Doorman {bus_config["name"] + " " if bus_config["prefix"] else ""}{"Basic " if host_config.get("basic") and firmware == "nuki-bridge" else ""}{"Basic" if host_config.get("basic") and firmware != "nuki-bridge" else "Nuki Bridge" if firmware == "nuki-bridge" else "Standard"} Firmware ({api_variant_desc})',
        f'# Base Board {host.upper()}',
        *([ 
            '',
            '# ESPHome Dashboard import and remote logging are not',
            '# supported in this firmware, as they require the API.',
            '# Available only via the Home Assistant API integration.',
        ] if api_variant == "custom" or api_variant == "homekit" else []),
        *([ 
            '',
            '# ESPHome Dashboard import is not supported in this',
            '# firmware, as it requires the API.',
            '# Available only via the Home Assistant API integration.',
        ] if api_variant == "mqtt" else []),
        '',
        '# You can change a few options here.',
        'substitutions:',
        f'  name: {yaml_text(values.get("name", device_name))}',
        f'  friendly_name: {yaml_text(values.get("friendly_name", device_friendly_name))}',
        f'  ap_password: {custom("ap_password") if "ap_password" in values else yaml_text("Op3n-Sesame!")}',
        # Defaults of the MQTT settings, they can still be changed on the device
        *[f'  {key}: {custom(key, "mqtt_password")}' for key in values if CUSTOM_VALUES[key]['group'] == 'mqtt'],
        '  # DO NOT CHANGE - INTERNALLY USED',
        f'  branch: "{branch}"',
        f'  firmware_type: "{firmware}"',
        f'  api_variant: "{api_variant}"',
        f'  host_platform: "{host}"',
        *([f'  firmware_bus: ".{bus}"'] if bus_config['prefix'] else []),
        *[f'  {key}: "{value}"' for key, value in bus_config.get('substitutions', {}).items()],
        '',
        'esphome:',
        '  name: "${name}"',
        '  friendly_name: "${friendly_name}"',
    ]

    if factory:
        # With an own network the firmware connects right away, without the setup access point
        if 'wifi_ssid' in values:
            content += [
                '',
                'wifi:',
                f'  ssid: {yaml_text(values["wifi_ssid"])}',
                *([f'  password: {yaml_text(values["wifi_password"])}'] if 'wifi_password' in values else []),
            ]

        # Only Home Assistant variant supports dashboard import
        # The others dont use the API
        # The imported configuration always uses the default audio package
        # and none of the own values
        if api_variant == "ha" and audio_package == DEFAULT_AUDIO_PACKAGE and not values:
            content += [
                '',
                'dashboard_import:',
                f'  package_import_url: github://azoninc/doorman/firmware/configurations/${{host_platform}}{"${firmware_bus}" if bus_config["prefix"] else ""}.${{api_variant}}.${{firmware_type}}.${{branch}}.yaml@${{branch}}',
                '  import_full_config: true',
            ]
    else:
        content += [
            '',
            'wifi:',
            '  ssid: !secret wifi_ssid',
            '  password: !secret wifi_password',
        ]

    packages = get_packages(host, api_variant, firmware, branch, factory, bus, audio_package)
    
    content += [
        '',
        'packages:'
    ]
    
    if branch == 'local' or factory:
        content.append('  host: !include ../packages/host/${host_platform}.yaml')
        for name, path in packages:
            content.append(f'  {name}: !include ../packages/{path}')
    else:
        content.append('  host: github://azoninc/doorman/firmware/packages/host/${host_platform}.yaml@${branch}')
        for name, path in packages:
            content.append(f'  {name}: github://azoninc/doorman/firmware/packages/{path}@${{branch}}')
    
    return '\n'.join(content)


# Configuration options
HOST_ARCHITECTURES = get_host_architectures()
API_VARIANTS = ['ha', 'mqtt', 'homekit', 'custom']
FIRMWARES = ['standard', 'nuki-bridge']
BRANCHES = ['master', 'dev', 'local']
FACTORY_BUILDS = [False, True]

def is_valid_combination(bus, host, api_variant, firmware, audio_package=DEFAULT_AUDIO_PACKAGE):
    """True if a firmware can be built from these options"""
    bus_config = BUSES.get(bus)
    audio_config = AUDIO_PACKAGES.get(audio_package)
    if bus_config is None or audio_config is None or not audio_config.get('available', True):
        return False
    if host != AUDIO_HOST and audio_package != DEFAULT_AUDIO_PACKAGE:
        return False
    host_config = HOSTS.get(host, {})
    if (
        (host_config.get('buses') is not None and bus not in host_config['buses'])
        or (host_config.get('api_variants') is not None and api_variant not in host_config['api_variants'])
        or (host_config.get('firmwares') is not None and firmware not in host_config['firmwares'])
    ):
        return False
    return (
        host in HOST_ARCHITECTURES
        and (bus_config['hosts'] is None or host in bus_config['hosts'])
        and api_variant in bus_config['api_variants']
        and firmware in bus_config['firmwares']
        and not (firmware == 'nuki-bridge' and 'mqtt' in api_variant)
        and not (firmware == 'nuki-bridge' and host == AUDIO_HOST)  # Not enough flash for audio + Nuki
        and (audio_config['api_variants'] is None or api_variant in audio_config['api_variants'])
        and (audio_config['buses'] is None or bus_config.get('packages', bus) in audio_config['buses'])
    )

def main():
    os.makedirs(os.path.join(FIRMWARE_DIR, 'configurations'), exist_ok=True)
    
    # Filter out invalid combinations before generating files
    combinations = [
        (bus, host, api_variant, firmware, branch, factory)
        for bus, bus_config in BUSES.items()
        for host, api_variant, firmware, branch, factory in product(HOST_ARCHITECTURES, API_VARIANTS, FIRMWARES, BRANCHES, FACTORY_BUILDS)
        if is_valid_combination(bus, host, api_variant, firmware)
        and not (factory and not bus_config['factory'])
        and not (factory and branch == 'local')  # CI builds make no sense for local
    ]

    for bus, host, api_variant, firmware, branch, factory in combinations:
        filename = get_config_name(host, api_variant, firmware, branch, factory, bus) + '.yaml'

        config_content = generate_yaml_content(host, api_variant, firmware, branch, factory, bus)

        # Write config YAML
        config_filepath = os.path.join(FIRMWARE_DIR, 'configurations', filename)
        with open(config_filepath, 'w', encoding='utf-8') as f:
            f.write(config_content)

        print(f'Generated: {filename}')

VALUES_ENV = 'DOORMAN_FIRMWARE_VALUES'

def cli():
    """
    Without arguments all configuration files are generated.

    The firmware build service uses the other two commands, so it offers
    exactly what this script knows:
      options  prints the available combinations as JSON
      config   prints the configuration of one combination
    """
    parser = argparse.ArgumentParser(description='Generates the Doorman firmware configurations')
    commands = parser.add_subparsers(dest='command')
    commands.add_parser('options', help='Print the available option combinations as JSON')
    config = commands.add_parser('config', help='Print the configuration of one combination')
    config.add_argument('--bus', required=True)
    config.add_argument('--host', required=True)
    config.add_argument('--api-variant', required=True)
    config.add_argument('--firmware', required=True)
    config.add_argument('--audio-package', default=DEFAULT_AUDIO_PACKAGE)
    config.add_argument('--branch', required=True, choices=BRANCHES)
    config.add_argument('--factory', action='store_true', help='Configuration of a prebuilt firmware, with the packages of this checkout')
    config.add_argument('--values-from-env', action='store_true', help=f'Own values as a JSON object in the environment variable {VALUES_ENV}, so passwords do not show up in the process list')
    args = parser.parse_args()

    if args.command == 'options':
        print(json.dumps({
            'combinations': [
                [bus, host, api_variant, firmware, audio_package]
                for bus in BUSES
                for host, api_variant, firmware, audio_package in product(HOST_ARCHITECTURES, API_VARIANTS, FIRMWARES, AUDIO_PACKAGES)
                if is_valid_combination(bus, host, api_variant, firmware, audio_package)
            ],
            'audio_host': AUDIO_HOST,
            'default_audio_package': DEFAULT_AUDIO_PACKAGE,
            'values': [{'key': key, **spec} for key, spec in CUSTOM_VALUES.items()],
        }))
    elif args.command == 'config':
        if not is_valid_combination(args.bus, args.host, args.api_variant, args.firmware, args.audio_package):
            parser.error('This combination of options is not available')
        try:
            values = json.loads(os.environ.get(VALUES_ENV) or '{}') if args.values_from_env else {}
            if not isinstance(values, dict):
                raise ValueError('The own values have to be an object')
            print(generate_yaml_content(args.host, args.api_variant, args.firmware, args.branch, args.factory, args.bus, args.audio_package, values))
        except ValueError as error:
            parser.error(str(error))
    else:
        main()

if __name__ == '__main__':
    cli()