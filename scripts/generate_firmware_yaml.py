import argparse
import json
import os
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
        'doorman-s3-rev2-audio'
    ]

    is_doorman_s3 = "doorman-s3" in host
    is_doorman_s3_rev_2 = "doorman-s3-rev2" in host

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
        ('rgb_status_led', 'common/rgb-status-led.yaml', True),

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
        ### Bus independent system
        ('system', 'base/system.yaml', True),
        ### Bus specific base
        ('base', f'base/{bus}.yaml', True),
        (f'base_{variant_bus.replace("-", "_")}', bus_variant_package, has_bus_variant_package),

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
        (f'api_{bus_key}', bus_api_package, bus_api_package is not None),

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
        (f'debug_utilities_{bus_key}', bus_debug_package, has_bus_debug_package and (branch == 'dev' or branch == 'local')),
        ('debug_component', 'debug/debug-component.yaml', branch == 'dev' or branch == 'local'),
        #('debug_component_psram', 'debug/debug-component.psram.yaml', (branch == 'dev' or branch == 'local') and has_psram),

        ## Other features
        ('pattern_events', 'pattern_events/pattern-events.yaml', True),
        (f'pattern_events_{bus_key}', bus_pattern_package, has_bus_pattern_package),
        ## TC:BUS only for now
        ('ring_to_open', 'ring_to_open/ring-to-open.yaml', True),
        (f'ring_to_open_{bus_key}', bus_rto_package, has_bus_rto_package),
        ('ring_to_open_homekit', 'ring_to_open/ring-to-open.homekit.yaml', api_variant == 'homekit'),
        ('ring_to_open_nuki', 'ring_to_open/ring-to-open-nuki.yaml', BUSES[bus]['apartment_doorbell'] and firmware == 'nuki-bridge'),
        ('indoor_station_settings', 'bus_devices/indoor-station-settings.yaml', is_tc_bus),
        ('addon_nuki_bridge', 'nuki/nuki-bridge.yaml', firmware == 'nuki-bridge'),
        ('interactive_setup', bus_setup_package, has_bus_setup_package),
        
        ## Add outdoor station for local tests
        ('outdoor_station', 'bus_devices/outdoor-station.yaml', is_tc_bus and branch == 'dev'),
        
        ## Experimental Features
        ### Virtual devices
        #('virtual_indoor_station', 'bus_devices/virtual-indoor-station.yaml', branch == 'local'),
        ('virtual_outdoor_station', 'bus_devices/virtual-outdoor-station.yaml', is_tc_bus and branch == 'local'),
        ### Configo component for serial interface
        # ('configo', 'serial_interface/configo.yaml', branch == 'local'),
    ]
    
    return [(name, path) for name, path, condition in packages_config if condition]

def get_config_name(host, api_variant, firmware, branch, factory=False, bus=DEFAULT_BUS):
    """File name without extension. Buses with a prefix add their name after the host."""
    bus_part = f'.{bus}' if BUSES[bus]['prefix'] else ''
    factory_suffix = '.factory' if factory else ''
    return f'{host}{bus_part}.{api_variant}.{firmware}.{branch}{factory_suffix}'

def generate_yaml_content(host, api_variant, firmware, branch, factory=False, bus=DEFAULT_BUS, audio_package=DEFAULT_AUDIO_PACKAGE):
    bus_config = BUSES[bus]

    api_variant_desc = {
        "ha": "Home Assistant",
        "mqtt": "MQTT",
        "homekit": "HomeKit",
    }.get(api_variant, "Custom")
    
    is_doorman_s3 = "doorman-s3" in host

    if branch == "local":
        device_name = "doorman-s3-local-dev" if is_doorman_s3 else "doorman-local-dev"
        device_friendly_name = "Doorman S3 (Development)" if is_doorman_s3 else "Doorman (Development)"
    else:
        device_name = "doorman-s3" if is_doorman_s3 else "doorman"
        device_friendly_name = "Doorman S3" if is_doorman_s3 else "Doorman"

    content = [
        f'# Doorman {bus_config["name"] + " " if bus_config["prefix"] else ""}{"Nuki Bridge" if firmware == "nuki-bridge" else "Standard"} Firmware ({api_variant_desc})',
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
        f'  name: "{device_name}"',
        f'  friendly_name: "{device_friendly_name}"',
        f'  ap_password: "Op3n-Sesame!"',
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
        # Only Home Assistant variant supports dashboard import
        # The others dont use the API
        # The imported configuration always uses the default audio package
        if api_variant == "ha" and audio_package == DEFAULT_AUDIO_PACKAGE:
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
        }))
    elif args.command == 'config':
        if not is_valid_combination(args.bus, args.host, args.api_variant, args.firmware, args.audio_package):
            parser.error('This combination of options is not available')
        print(generate_yaml_content(args.host, args.api_variant, args.firmware, args.branch, args.factory, args.bus, args.audio_package))
    else:
        main()

if __name__ == '__main__':
    cli()