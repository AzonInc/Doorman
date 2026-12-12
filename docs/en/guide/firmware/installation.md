---
description: Step-by-step guide for installing or updating the Doorman firmware, including Web Serial, the web interface, and Home Assistant integration.
---

<script setup>
import { ref, watch, nextTick } from 'vue';
import { inBrowser } from 'vitepress'
import pkg from '../../../package.json';
// Intercom system selected in the navigation, the configurations below follow it
import { computed } from 'vue';
import { SYSTEMS, system as selectedSystem } from '../../../.vitepress/theme/system'

const selectedSystemName = computed(() => SYSTEMS.find((s) => s.key === selectedSystem.value)?.name)
</script>
<script>
// Intercom system selected in the navigation, shared by all pages
import { system, selectSystem } from '../../../.vitepress/theme/system'

export default {
    data() {
        return {
            baseUrl: '../../firmware/release/',
            platform: '',
            extension: '',
            bus: 'tc-bus',
            step_index: 0,
            // Only known in the browser. Until then neither the assistant nor the hint is shown, so the
            // page the server rendered and the one of the browser start out the same.
            web_serial_available: null,
            max_step: 0,
            step_titles: { platform: 'Which hardware do you use?', extension: 'Do you have an extension board?', bus: 'Which system does your intercom use?', integration: 'Do you use any smart home system?', variant: 'What about some extras?', summary: 'Let\'s summon the firmware spirits!' },
            step_labels: { platform: 'Hardware', extension: 'Extension', bus: 'System', integration: 'Smart Home', variant: 'Extras', summary: 'Install' },
            step_descriptions: { platform: 'Choose the board you are going to flash. For a Doorman S3, the hardware revision tells you which option fits.', extension: 'Extension boards are plugged onto the Doorman S3. Choose <b>No Extension</b> if you only have the core board.', bus: 'Doorman has to know how your intercom communicates. Systems marked with the flask icon are experimental.', integration: 'This decides how Doorman connects to your smart home. You can switch later by installing another firmware.', variant: 'Optional extras on top of the basic features.', summary: 'Check your selection, connect your Doorman via USB-C and start the installation.' },
            integration: '',
            bus_options: [
                {
                    key: 'tc-bus',
                    brand: 'TCS / Koch',
                    title: 'TC:BUS',
                    name: 'TC:BUS',
                    icon: '',
                    iconColor: '',
                    details: 'TCS and Koch, as well as rebranded Niko, Scantron and older Jung models.',
                },
                {
                    key: 'scs-bus',
                    brand: 'BTicino / Legrand / Tegui',
                    title: 'SCS:BUS',
                    experimental: true,
                    name: 'SCS:BUS',
                    icon: '',
                    iconColor: '',
                    details: 'BTicino, Legrand and Tegui 2-wire systems.',
                    requirement: 'Core Board 2.3.x or newer',
                },
                {
                    key: 'siedle-in-home-bus',
                    brand: 'Siedle / Jung',
                    title: 'IN-HOME-BUS',
                    experimental: true,
                    name: 'SIEDLE:IN-HOME-BUS',
                    icon: '',
                    iconColor: '',
                    details: 'Siedle systems and newer Jung models with the In-Home bus.',
                    requirement: 'Core Board 2.2.x or newer',
                },
                {
                    key: 'siedle-1n',
                    brand: 'Siedle',
                    title: '1+n',
                    experimental: true,
                    name: 'SIEDLE:1+n',
                    icon: '',
                    iconColor: '',
                    details: '1+n technology, e.g. HTS 711 or HTS 811.',
                    requirement: 'Core Board 2.3.x or newer',
                },
                {
                    key: 'siedle-6n',
                    brand: 'Siedle',
                    title: '6+n',
                    experimental: true,
                    name: 'SIEDLE:6+n',
                    icon: '',
                    iconColor: '',
                    details: 'Older 6+n technology, e.g. HT 511 or HT 611.',
                    requirement: 'Core Board 2.3.x or newer',
                },
            ],
            variant: '',
            platform_options: [
                {
                    key: 'doorman-s3-rev2',
                    group: 'doorman',
                    brand: 'Core Board',
                    title: 'Doorman S3 <span class="VPBadge tip">2.x.x</span>',
                    name: 'Doorman S3 (2.x.x)',
                    icon: '',
                    iconColor: '',
                    details: 'Boards with the extension board connector. Supports further intercom systems besides TC:BUS, depending on the revision.',
                    buses: ['tc-bus', 'scs-bus', 'siedle-in-home-bus', 'siedle-1n', 'siedle-6n'],
                    extensions: [
                        {
                            key: 'none',
                            name: 'No Extension',
                            icon: '',
                            iconColor: '',
                            details: 'Only the Doorman Core Board.',
                        },
                        {
                            key: 'audio',
                            name: 'Audio Extension',
                            icon: '',
                            iconColor: '',
                            details: 'I have an Audio Extension Board installed.',
                        }
                    ]
                },
                {
                    key: 'doorman-s3',
                    group: 'doorman',
                    brand: 'Core Board',
                    title: 'Doorman S3 <span class="VPBadge tip">1.x.x</span>',
                    name: 'Doorman S3 (1.x.x)',
                    icon: '',
                    iconColor: '',
                    details: 'Older boards without the extension board connector, for TC:BUS only.',
                    requirement: 'Not for revision 1.4.0',
                    extensions: null
                },
                {
                    key: 'doorman-s3-quad',
                    group: 'doorman',
                    brand: 'Core Board',
                    title: 'Doorman S3 <span class="VPBadge tip">1.4.0</span>',
                    name: 'Doorman S3 (1.4.0)',
                    icon: '',
                    iconColor: '',
                    details: 'Only for revision <code>1.4.0</code>, which has a different memory type (Quad PSRAM).',
                    extensions: null
                },
                {
                    // Basic firmware without bus functions, audio and relay
                    key: 'doorman-ffi',
                    group: 'doorman',
                    brand: 'Smart Slot',
                    title: 'Doorman FFI',
                    name: 'Doorman FFI',
                    icon: '',
                    iconColor: '',
                    details: 'Plug-in gateway for the Smart Slot of TCS TASTA and SENSO, Koch 60 and 70 indoor stations.',
                    requirement: 'Basic firmware: system, Wi-Fi, updates, smart home connection and Nuki Bridge, no intercom functions yet',
                    // What the basic firmware exists for
                    integrations: ['ha', 'mqtt', 'custom'],
                    extensions: null
                },
                {
                    key: 'esp32-s3',
                    group: 'generic',
                    brand: 'Generic',
                    title: 'ESP32-S3 <span class="VPBadge tip">Octal</span>',
                    name: 'ESP32-S3 (Octal)',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32-S3 boards with at least 8&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32-s3-quad',
                    group: 'generic',
                    brand: 'Generic',
                    title: 'ESP32-S3 <span class="VPBadge tip">Quad</span>',
                    name: 'ESP32-S3 (Quad)',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32-S3 boards with up to 4&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32',
                    group: 'generic',
                    brand: 'Generic',
                    title: 'ESP32',
                    name: 'ESP32',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32 boards (no variant) without PSRAM.',
                    extensions: null
                },
            ],
            integration_options: [
                {
                    key: 'ha',
                    name: 'Home Assistant',
                    icon: '<img src="/icons/home-assistant.svg" />',
                    iconColor: '',
                    details: 'I use Home Assistant and want the easiest way to integrate Doorman with my smart home.',
                },
                {
                    key: 'mqtt',
                    name: 'MQTT',
                    icon: '<img src="/icons/mqtt-ver-transp.svg" />',
                    iconColor: '#606',
                    details: 'I want Doorman to connect directly to my MQTT broker to use it with other platforms.',
                },
                {
                    key: 'homekit',
                    name: 'Apple HomeKit',
                    icon: '<img src="/icons/homekit.png" />',
                    iconColor: '',
                    details: 'I use Apple Home and want to connect Doorman easily through HomeKit.',
                },
                {
                    key: 'custom',
                    name: 'Standalone',
                    icon: '<img src="/icons/fluent-emoji-sparkles.png" />',
                    iconColor: '',
                    details: 'I don\'t use a smart home system — I just want Doorman to work on its own over Wi-Fi.',
                },
            ],
            variant_options: [
                {
                    key: 'standard',
                    name: 'Standard',
                    icon: '',
                    iconColor: '',
                    details: 'I only need the basic features to control my intercom — nothing extra.',
                },
                {
                    key: 'nuki-bridge',
                    name: 'Nuki Bridge',
                    icon: '',
                    iconColor: '',
                    details: 'I also want to control my Nuki Smart Lock and use Ring to Open with the apartment doorbell.',
                }
            ],
        }
    },
    watch: {
        platform(newPlatform, oldPlatform) {
            localStorage.setItem("fw_platform", newPlatform);

            const selectedPlatform = this.platform_options.find(p => p.key === newPlatform);

            // A board without every firmware falls back to what it has
            if (selectedPlatform?.integrations && this.integration && !selectedPlatform.integrations.includes(this.integration)) {
                this.integration = selectedPlatform.integrations[0];
            }
            if (selectedPlatform?.variants && !selectedPlatform.variants.includes(this.variant)) {
                this.variant = selectedPlatform.variants[0];
            }

            if (!selectedPlatform?.extensions) {
                this.extension = 'none';
            } else if (!selectedPlatform.extensions.find(e => e.key === this.extension)) {
                this.extension = 'none';
            }
        },
        extension(newExtension, oldExtension) {
            if (!this.is_variant_allowed(this.variant)) {
                this.variant = 'standard';
            }
        },
        integration(newIntegration, oldIntegration) {
            localStorage.setItem("fw_integration", newIntegration);
            if (!this.is_variant_allowed(this.variant)) {
                this.variant = 'standard';
            }
        },
        variant(newVariant, oldVariant) {
            localStorage.setItem("fw_variant", newVariant);
        },
        bus(newBus, oldBus) {
            // A fallback for hardware without this system must not change the documentation
            if (this.available_buses.includes(system.value) || newBus !== 'tc-bus') {
                selectSystem(newBus);
            }
            if (!this.is_variant_allowed(this.variant)) {
                this.variant = 'standard';
            }
        },
        available_buses(newBuses, oldBuses) {
            if (newBuses.includes(system.value)) {
                this.bus = system.value;
            } else if (!newBuses.includes(this.bus)) {
                this.bus = 'tc-bus';
            }
        },
        valid_manifest(newVariant, oldVariant) {
            this.applyWebInstallOverrides();
        },
        current_step(newStep, oldStep) {
            this.applyWebInstallOverrides();
        },
        steps(newSteps, oldSteps) {
            if (this.step_index >= newSteps.length) {
                this.step_index = newSteps.length - 1;
            }
        },
        manifest_file(newVariant, oldVariant) {
            this.applyWebInstallOverrides();
        }
    },
    computed: {
        selected_platform() {
            return this.platform_options.find(p => p.key === this.platform);
        },
        platform_extensions() {
            return this.selected_platform?.extensions || null;
        },
        platform_string() {
            if (!this.extension || this.extension === 'none') {
                return this.platform;
            }

            return `${this.platform}-${this.extension}`;
        },
        available_buses() {
            return this.selected_platform?.buses || ['tc-bus'];
        },
        platform_buses() {
            return this.bus_options.filter(b => this.available_buses.includes(b.key));
        },
        steps() {
            const steps = ['platform'];
            if (this.platform_extensions) steps.push('extension');
            if (this.platform_buses.length > 1) steps.push('bus');
            steps.push('integration', 'variant', 'summary');
            return steps;
        },
        current_step() {
            return this.steps[Math.min(this.step_index, this.steps.length - 1)];
        },
        can_continue() {
            const value = this.selection(this.current_step);
            const option = this.step_options(this.current_step).find(o => o.key === value);
            return !!option && !this.is_option_disabled(this.current_step, option);
        },
        has_experimental() {
            return this.steps.slice(0, -1).some(s => this.selected_option(s)?.experimental);
        },
        fw_string() {
            return [
                this.platform_string,
                ...(this.bus && this.bus !== 'tc-bus' ? [this.bus] : []),
                this.integration,
                this.variant
            ].join('.');
        },
        manifest_file() {
            return this.baseUrl + this.fw_string + '/manifest.json';
        },
        valid_manifest() {
            return this.platform && this.integration && this.variant;
        },
        notes() {
            if(this.platform == 'doorman-ffi') {
                return '<b>Doorman FFI</b> gets the basic firmware: it connects to your Wi-Fi and smart home, can be updated and can act as a Nuki Bridge, but it has no bus and intercom functions yet. The board has no USB port, connect it through its serial test points with a USB serial adapter to install the firmware.';
            }
            if(this.integration == 'mqtt') {
                return 'The firmware requires further setup after flashing! Please take a look at the <a href="./mqtt#setup">MQTT Setup instructions</a>.';
            }
            else if(this.integration == 'homekit') {
                return 'Please take a look at the <a href="./homekit#pairing">HomeKit pairing instructions</a> after flashing.';
            }
            return '';
        },
        is_variant_allowed() {
            return (variant) => {
                return !this.incompatible_option_name(variant);
            };
        },
        incompatible_option_name() {
            const incompat_integration = {
                mqtt: ['nuki-bridge'],
                homekit: ['nuki-bridge'],
            };
            const incompat_bus = {};
            const incompat_extension = {
                audio: ['nuki-bridge'],
            };
            return (variant) => {
                // The option itself can be a smart home system or an extra the board has no firmware for
                const board = this.selected_platform;
                const is_integration = this.integration_options.some(opt => opt.key === variant);
                const limited = is_integration ? board?.integrations : board?.variants;
                if (limited && !limited.includes(variant)) {
                    return board.name;
                }
                if (is_integration) return null;
                if (this.extension && incompat_extension[this.extension]?.includes(variant)) {
                    return this.platform_extensions?.find(opt => opt.key === this.extension)?.name || this.extension;
                }
                if (this.bus && incompat_bus[this.bus]?.includes(variant)) {
                    return this.bus_options.find(opt => opt.key === this.bus)?.name || this.bus;
                }
                if (this.integration && incompat_integration[this.integration]?.includes(variant)) {
                    return this.integration_options.find(opt => opt.key === this.integration)?.name || this.integration;
                }
                return null;
            };
        },
        variant_incompatibility_message() {
            return (variant) => `Unfortunately this option can't be used together with <b>${this.incompatible_option_name(variant)}</b> because of technical limitations.`;
        },
    },
    methods: {
        step_options(step) {
            return {
                platform: this.platform_options,
                extension: this.platform_extensions || [],
                bus: this.platform_buses,
                integration: this.integration_options,
                variant: this.variant_options,
            }[step] || [];
        },
        selection(step) {
            return this[step];
        },
        select(step, key) {
            this[step] = key;
            // Later steps may depend on this choice
            this.max_step = this.step_index;
        },
        selected_option(step) {
            return this.step_options(step).find(o => o.key === this.selection(step));
        },
        // The hardware step shows the Doorman boards and the generic boards as two groups
        option_groups(step) {
            const options = this.step_options(step);
            if (step !== 'platform') return [options];
            const groups = [];
            for (const option of options) {
                const last = groups[groups.length - 1];
                if (last && last[0].group === option.group) last.push(option);
                else groups.push([option]);
            }
            return groups;
        },
        is_option_disabled(step, option) {
            return !!option.disabled || ((step === 'variant' || step === 'integration') && !this.is_variant_allowed(option.key));
        },
        next_step() {
            if (!this.can_continue) return;
            this.go_to(this.step_index + 1, true);
        },
        go_to(index, force = false) {
            if (index < 0 || index >= this.steps.length) return;
            if (!force && index > this.max_step) return;
            this.step_index = index;
            this.max_step = Math.max(this.max_step, index);
        },
        async applyWebInstallOverrides() {
            await this.$nextTick();

            const button = this.$refs.webInstallBtn;
            if (!button) return;
            button.overrides = {
                checkSameFirmware(manifest, improvInfo) {
                    const manifestFirmware = manifest?.name?.toLowerCase() ?? '';
                    const deviceFirmware = improvInfo?.firmware?.toLowerCase() ?? '';
                    const firmwareName = deviceFirmware.split('.')[1];

                    return manifestFirmware.includes(firmwareName);
                }
            };
        }
    },
    async mounted() {
        this.web_serial_available = navigator.serial != undefined;
        if (!this.platform && localStorage.getItem("fw_platform") != null) {
            this.platform = localStorage.getItem("fw_platform");
        }
        if (!this.integration && localStorage.getItem("fw_integration") != null) {
            this.integration = localStorage.getItem("fw_integration");
        }
        // Follows the system switch of the navigation. The layout restores the saved
        // system after this page is mounted, so the value is watched.
        this.$watch(() => system.value, (value) => {
            if (this.available_buses.includes(value)) {
                this.bus = value;
            }
        }, { immediate: true });
        if (!this.variant && localStorage.getItem("fw_variant") != null) {
            this.variant = localStorage.getItem("fw_variant");
        }
        if (!this.variant) {
            this.variant = 'standard';
        }
    }
}
</script>

# Install or Update Firmware <Badge type="tip" :text="pkg.version" />

On this page, you'll find all available methods to install or update the Doorman firmware. Whether you're flashing the firmware for the first time or applying the latest update, the instructions here will guide you step-by-step — including direct installation via Web Serial, updates through the firmware web interface, and integration with Home Assistant's update system.

::: tip IMPORTANT
Be aware that some **updates may introduce breaking changes** — always review the [changelogs](../../changelog/firmware.md) carefully to ensure your system functions reliably in critical situations.
:::

## Web Serial <Badge type="tip" text="Latest release build, no customization" />
Connect your **Doorman S3** via USB-C and use the configuration assistant below to install the latest firmware directly via Web Serial — perfect for first-time setup.

This guided process ensures seamless integration with the Home Assistant API and makes future community-driven updates easy to apply.

<div v-if="web_serial_available" class="fw_wizard">
    <div class="stepper_box short">
        <ol class="order_stepper">
            <li v-for="(s, index) in steps" :key="s" :class="{ active: index === step_index, done: index < step_index, reachable: index <= max_step }" :aria-current="index === step_index ? 'step' : undefined" @click="go_to(index)"><span class="dot">{{ index < step_index ? '✓' : index + 1 }}</span><span class="label">{{ step_labels[s] }}</span></li>
        </ol>
    </div>
    <div class="wizard_intro">
        <b>{{ step_titles[current_step] }}</b>
        <span v-html="step_descriptions[current_step]"></span>
    </div>
    <template v-if="current_step !== 'summary'">
    <div v-for="(group, group_index) in option_groups(current_step)" :key="current_step + group_index" class="firmware_option_row" :class="{ fw_option_group: group_index > 0, half: group.length === 4 }">
        <label class="firmware_option" v-for="option in group" :key="current_step + option.key">
            <input type="radio" class="reset_default" :name="'fw_' + current_step" :disabled="is_option_disabled(current_step, option)" :checked="selection(current_step) === option.key" @change="select(current_step, option.key)">
            <span class="checkmark">
                <span v-if="option.experimental" class="fw_experimental_corner" title="Experimental"><icon-ph-flask-bold /></span>
                <div class="icon" :style="{ 'background-color': option.iconColor }" v-if="option.icon" v-html="option.icon"></div>
                <div v-if="option.brand" class="fw_overline">{{ option.brand }}</div>
                <div class="title" v-html="option.title || option.name"></div>
                <div class="details" v-html="is_option_disabled(current_step, option) && !option.disabled ? variant_incompatibility_message(option.key) : option.details"></div>
                <div v-if="option.requirement" class="fw_requirement">{{ option.requirement }}</div>
            </span>
        </label>
    </div>
    </template>
    <div v-else>
        <table class="fw_wizard_summary">
            <tbody>
                <tr v-for="(s, index) in steps.slice(0, -1)" :key="s">
                    <td>{{ step_labels[s] }}</td>
                    <td><strong v-html="selected_option(s)?.name"></strong><span v-if="selected_option(s)?.experimental" class="fw_experimental_inline"><icon-ph-flask-bold class="fw_inline_icon" /> Experimental</span></td>
                    <td><a @click="go_to(index)">Change</a></td>
                </tr>
            </tbody>
        </table>
        <div v-if="has_experimental" class="warning custom-block">
            <p class="custom-block-title">EXPERIMENTAL</p>
            <p>You selected an experimental option. It has not been tested much on real hardware yet, so expect bugs and missing features.</p>
        </div>
        <div v-if="notes" class="note custom-block">
            <p class="custom-block-title">NOTE</p>
            <p v-html="notes"></p>
        </div>
    </div>
    <div class="fw_wizard_nav custom-layout">
        <a class="btn alt" :class="{ hidden: step_index === 0 }" @click="go_to(step_index - 1)"><icon-mdi-chevron-left /> Back</a>
        <a v-if="current_step !== 'summary'" class="btn" :class="{ disabled: !can_continue }" @click="next_step()">Next <icon-mdi-chevron-right /></a>
        <esp-web-install-button v-else-if="valid_manifest" ref="webInstallBtn" :manifest="manifest_file">
            <button slot="activate">
                <div class="custom-layout">
                    <a class="btn">Install or Update Firmware</a>
                </div>
            </button>
            <div slot="unsupported">
                <div class="danger custom-block">
                    <p class="custom-block-title">OH SNAP!</p>
                    <p>Your Browser doesn't support Web Serial :( Please use a Chromium-based browser instead.</p>
                </div>
            </div>
            <div slot="not-allowed">
                <div class="danger custom-block">
                    <p class="custom-block-title">OH SNAP!</p>
                    <p>You are not allowed to use this on HTTP :(</p>
                </div>
            </div>
        </esp-web-install-button>
    </div>
</div>
<div v-else-if="web_serial_available === false">
    <div class="danger custom-block">
        <p class="custom-block-title">BROWSER INCOMPATIBLE</p>
        <p>Since your browser doesn't support Web Serial, the configuration assistant isn't available. Please use a Chromium-based browser instead.</p>
    </div>
</div>

## Integrated OTA Updates <Badge type="tip" text="Latest release build, no customization" />
The firmware supports OTA updates right out of the box, so you can install the latest version with a single click — quick, easy, and hassle-free.

When integrated with Home Assistant, Doorman updates will even show up directly in your Updates list, making it even more convenient to stay up to date.

To update, simply click the `Update` button in the firmware's web interface or use the Update list in Home Assistant.

## ESPHome CLI / Dashboard <Badge type="warning" text="Full customization" />
If you want full customization and the ability to add your own sensors, automations, or features, this is your way to go — ideal for power users who prefer complete control over their setup.

### ESPHome Dashboard
You can adopt Doorman to your [ESPHome Dashboard](https://my.home-assistant.io/redirect/supervisor_ingress/?addon=5c53de3b_esphome) and flash a customized firmware variant.

::: warning RESTRICTION
The Dashboard import does only work if you have flashed the `Home Assistant` Smart Home integration firmware.
:::

The adopted configuration could look like this:
<div v-if="selectedSystem === 'tc-bus'">

```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.ha.standard.master.yaml-->
```

</div>
<div v-if="selectedSystem === 'scs-bus'">

```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.ha.standard.master.yaml-->
```

</div>
<div v-if="selectedSystem === 'siedle-in-home-bus'">

```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.ha.standard.master.yaml-->
```

</div>
<div v-if="selectedSystem === 'siedle-1n'">

```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.ha.standard.master.yaml-->
```

</div>
<div v-if="selectedSystem === 'siedle-6n'">

```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.ha.standard.master.yaml-->
```

</div>

### ESPHome CLI
If you choose this option, you likely know what you're doing — just run the following command with your YAML configuration file.

If you prefer using the MQTT-only firmware, simply apply the provided MQTT example YAML tailored for your board below.

```sh
esphome run <yamlfile.yaml>
```

## Board Configuration Files

### Default GPIO configuration
| Component      | Doorman 2.x.x | Doorman 1.x.x | ESP32-S3 | ESP32    |
| -------------- | :-----------: | :-----------: | :------: | :------: |
| Status LED     | GPIO 1        | GPIO 1        | GPIO 1   | GPIO 2   |
| RGB Status LED | GPIO 2        | GPIO 2        | GPIO 2   | GPIO 4   |
| SIEDLE ERT     | GPIO 4        | /             | /        | /        |
| SIEDLE:IHB TX Carrier | GPIO 5        | /             | /        | /        |
| SIEDLE:IHB TX Data    | GPIO 6        | /             | /        | /        |
| TC:BUS TX      | GPIO 8        | GPIO 8        | GPIO 8   | GPIO 23  |
| TC:BUS RX      | GPIO 9        | GPIO 9        | GPIO 9   | GPIO 22  |
| ADC Input      | GPIO 10       | GPIO 10       | GPIO 10  | GPIO 36  |
| SIEDLE:IHB RX Data | GPIO 11        | /             | /        | /        |
| SCS:BUS RX (2.3.x+) | GPIO 12     | /             | /        | /        |
| SCS:BUS TX (2.3.x+) | GPIO 38     | /             | /        | /        |
| Relay          | GPIO 42       | GPIO 42       | GPIO 42  | GPIO 21  |
| External Button| GPIO 41       | GPIO 41       | GPIO 41  | GPIO 20  |

Doorman FFI has its own pins, see the [Doorman FFI reference](../../reference/smart-slot#gpio).


### Standard Firmware
The configurations are shown for <b>{{ selectedSystemName }}</b>, the intercom system selected in the sidebar.

<div v-if="selectedSystem === 'tc-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (2.0+) + Audio Extension Board
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (1.5+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (1.4)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.custom.standard.master.yaml-->
```
:::

::: details Doorman FFI (basic firmware)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-ffi.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-ffi.mqtt.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-ffi.custom.standard.master.yaml-->
```
:::

::: details ESP32-S3 (Octal PSRAM)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32-s3.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/esp32-s3.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/esp32-s3.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32-s3.custom.standard.master.yaml-->
```
:::

::: details ESP32-S3 (Quad PSRAM)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.custom.standard.master.yaml-->
```
:::

::: details Generic ESP32
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/esp32.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/esp32.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32.custom.standard.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'scs-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (2.0+) + Audio Extension Board
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.scs-bus.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.scs-bus.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.scs-bus.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.scs-bus.custom.standard.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-in-home-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (2.0+) + Audio Extension Board
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-in-home-bus.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-in-home-bus.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-in-home-bus.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-in-home-bus.custom.standard.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-1n'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (2.0+) + Audio Extension Board
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-1n.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-1n.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-1n.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-1n.custom.standard.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-6n'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.custom.standard.master.yaml-->
```
:::

::: details Doorman S3 (2.0+) + Audio Extension Board
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-6n.ha.standard.master.yaml-->
```
```yaml [MQTT]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-6n.mqtt.standard.master.yaml-->
```
```yaml [HomeKit]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-6n.homekit.standard.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2-audio.siedle-6n.custom.standard.master.yaml-->
```
:::

</div>

### Nuki Bridge Firmware
The configurations are shown for <b>{{ selectedSystemName }}</b>, the intercom system selected in the sidebar.

<div v-if="selectedSystem === 'tc-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.custom.nuki-bridge.master.yaml-->
```
:::

::: details Doorman S3 (1.5+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3.custom.nuki-bridge.master.yaml-->
```
:::

::: details Doorman S3 (1.4)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-quad.custom.nuki-bridge.master.yaml-->
```
:::

::: details Doorman FFI (basic firmware)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-ffi.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-ffi.custom.nuki-bridge.master.yaml-->
```
:::

::: details ESP32-S3 (Octal PSRAM)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32-s3.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32-s3.custom.nuki-bridge.master.yaml-->
```
:::

::: details ESP32-S3 (Quad PSRAM)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32-s3-quad.custom.nuki-bridge.master.yaml-->
```
:::

::: details Generic ESP32
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/esp32.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/esp32.custom.nuki-bridge.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'scs-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.scs-bus.custom.nuki-bridge.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-in-home-bus'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.custom.nuki-bridge.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-1n'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-1n.custom.nuki-bridge.master.yaml-->
```
:::

</div>
<div v-if="selectedSystem === 'siedle-6n'">

::: details Doorman S3 (2.0+)
::: code-group
```yaml [Home Assistant]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.ha.nuki-bridge.master.yaml-->
```
```yaml [Custom]
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.siedle-6n.custom.nuki-bridge.master.yaml-->
```
:::

</div>

## Experimental Firmware

You can switch to the development branch by enabling the `Experimental Firmware` option in the Doorman web interface or Home Assistant to access the latest features and fixes.

::: tip HELP WANTED
Please report any issues you encounter - your feedback helps us improve stability and deliver a reliable firmware in the future.
:::

## Firmware Alternatives

### Doorman <Badge type="tip" text="Arduino Framework" />
If you're looking for a firmware that's more **customizable through code**, there's a great alternative developed by [@peteh](https://github.com/peteh). Check it out on [GitHub](https://github.com/peteh/doorman).

::: tip
This version is ideal for developers or advanced users who want full control over the logic and behavior of their Doorman setup.
:::