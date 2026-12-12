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
            baseUrl: '../../../firmware/release/',
            platform: '',
            extension: '',
            bus: 'tc-bus',
            step_index: 0,
            // Only known in the browser. Until then neither the assistant nor the hint is shown, so the
            // page the server rendered and the one of the browser start out the same.
            web_serial_available: null,
            max_step: 0,
            step_titles: { platform: 'Welche Hardware nutzt du?', extension: 'Hast du ein Erweiterungs Board?', bus: 'Welches System nutzt deine Gegensprechanlage?', integration: 'Nutzt du irgendein Smart Home System?', variant: 'Darf\'s vielleicht etwas mehr sein?', summary: 'Jetzt wird geflasht – und zwar mit Stil!' },
            step_labels: { platform: 'Hardware', extension: 'Erweiterung', bus: 'System', integration: 'Smart Home', variant: 'Extras', summary: 'Installieren' },
            step_descriptions: { platform: 'Wähle das Board, das du flashen möchtest. Beim Doorman S3 zeigt dir die Hardware-Revision, welche Option passt.', extension: 'Erweiterungs Boards werden auf den Doorman S3 gesteckt. Wähle <b>No Extension</b>, wenn du nur das Core Board hast.', bus: 'Doorman muss wissen, wie deine Gegensprechanlage kommuniziert. Systeme mit dem Kolben-Icon sind experimentell.', integration: 'Das legt fest, wie Doorman mit deinem Smart Home verbunden wird. Du kannst später wechseln, indem du eine andere Firmware installierst.', variant: 'Optionale Extras zusätzlich zu den Grundfunktionen.', summary: 'Prüfe deine Auswahl, verbinde deinen Doorman per USB-C und starte die Installation.' },
            integration: '',
            bus_options: [
                {
                    key: 'tc-bus',
                    brand: 'TCS / Koch',
                    title: 'TC:BUS',
                    name: 'TC:BUS',
                    icon: '',
                    iconColor: '',
                    details: 'TCS und Koch sowie baugleiche Modelle von Niko, Scantron und ältere von Jung.',
                },
                {
                    key: 'scs-bus',
                    brand: 'BTicino / Legrand / Tegui',
                    title: 'SCS:BUS',
                    experimental: true,
                    name: 'SCS:BUS',
                    icon: '',
                    iconColor: '',
                    details: '2-Draht-Anlagen von BTicino, Legrand und Tegui.',
                    requirement: 'Core Board 2.3.x oder neuer',
                },
                {
                    key: 'siedle-in-home-bus',
                    brand: 'Siedle / Jung',
                    title: 'IN-HOME-BUS',
                    experimental: true,
                    name: 'SIEDLE:IN-HOME-BUS',
                    icon: '',
                    iconColor: '',
                    details: 'Siedle-Anlagen und neuere Jung-Modelle mit In-Home-Bus.',
                    requirement: 'Core Board 2.2.x oder neuer',
                },
                {
                    key: 'siedle-1n',
                    brand: 'Siedle',
                    title: '1+n',
                    experimental: true,
                    name: 'SIEDLE:1+n',
                    icon: '',
                    iconColor: '',
                    details: '1+n-Technik, z.B. HTS 711 oder HTS 811.',
                    requirement: 'Core Board 2.3.x oder neuer',
                },
                {
                    key: 'siedle-6n',
                    brand: 'Siedle',
                    title: '6+n',
                    experimental: true,
                    name: 'SIEDLE:6+n',
                    icon: '',
                    iconColor: '',
                    details: 'Ältere 6+n-Technik, z.B. HT 511 oder HT 611.',
                    requirement: 'Core Board 2.3.x oder neuer',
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
                    details: 'Boards mit Steckverbinder für Erweiterungen. Unterstützt je nach Revision weitere Systeme neben TC:BUS.',
                    buses: ['tc-bus', 'scs-bus', 'siedle-in-home-bus', 'siedle-1n', 'siedle-6n'],
                    extensions: [
                        {
                            key: 'none',
                            name: 'Keine Erweiterung',
                            icon: '',
                            iconColor: '',
                            details: 'Nur das Doorman Core Board.',
                        },
                        {
                            key: 'audio',
                            name: 'Audio Erweiterung',
                            icon: '',
                            iconColor: '',
                            details: 'Ich habe ein Audio Erweiterungs Board installiert.',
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
                    details: 'Ältere Boards ohne Steckverbinder für Erweiterungen, nur für TC:BUS.',
                    requirement: 'Nicht für Revision 1.4.0',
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
                    details: 'Nur für Revision <code>1.4.0</code>, die einen anderen Speichertyp hat (Quad PSRAM).',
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
                    details: 'Steck-Gateway für den Smart Slot von TCS TASTA und SENSO, Koch 60 und 70 Innenstationen.',
                    requirement: 'Basis-Firmware: System, WLAN, Updates, Smart-Home-Anbindung und Nuki Bridge, noch keine Funktionen der Gegensprechanlage',
                    // What the basic firmware exists for
                    integrations: ['ha', 'mqtt', 'custom'],
                    extensions: null
                },
                {
                    key: 'esp32-s3',
                    group: 'generic',
                    brand: 'Generisch',
                    title: 'ESP32-S3 <span class="VPBadge tip">Octal</span>',
                    name: 'ESP32-S3 (Octal)',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32-S3 Boards mit mindestens 8&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32-s3-quad',
                    group: 'generic',
                    brand: 'Generisch',
                    title: 'ESP32-S3 <span class="VPBadge tip">Quad</span>',
                    name: 'ESP32-S3 (Quad)',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32-S3 Boards mit bis zu 4&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32',
                    group: 'generic',
                    brand: 'Generisch',
                    title: 'ESP32',
                    name: 'ESP32',
                    icon: '',
                    iconColor: '',
                    details: 'ESP32 Boards (keine Variante) ohne PSRAM.',
                    extensions: null
                },
            ],
            integration_options: [
                {
                    key: 'ha',
                    name: 'Home Assistant',
                    icon: '<img src="/icons/home-assistant.svg" />',
                    iconColor: '',
                    details: 'Ich nutze Home Assistant und will Doorman möglichst einfach in mein Smart Home einbinden.',
                },
                {
                    key: 'mqtt',
                    name: 'MQTT',
                    icon: '<img src="/icons/mqtt-ver-transp.svg" />',
                    iconColor: '#606',
                    details: 'Ich möchte Doorman direkt mit meinem MQTT-Broker verbinden und auf anderen Plattformen nutzen.',
                },
                {
                    key: 'homekit',
                    name: 'HomeKit',
                    icon: '<img src="/icons/homekit.png" />',
                    iconColor: '',
                    details: 'Ich verwende Apple Home und möchte Doorman einfach und bequem über HomeKit einbinden.',
                },
                {
                    key: 'custom',
                    name: 'Standalone',
                    icon: '<img src="/icons/fluent-emoji-sparkles.png" />',
                    iconColor: '',
                    details: 'Ich nutze kein Smart Home – Doorman soll einfach eigenständig über WLAN funktionieren.',
                },
            ],
            variant_options: [
                {
                    key: 'standard',
                    name: 'Standard',
                    icon: '',
                    iconColor: '',
                    details: 'Ich brauche nur die Grundfunktionen, um meine Gegensprechanlage zu steuern – mehr nicht.',
                },
                {
                    key: 'nuki-bridge',
                    name: 'Nuki Bridge',
                    icon: '',
                    iconColor: '',
                    details: 'Ich will zusätzlich mein Nuki Smart Lock steuern und Ring To Open auch über die Wohnungsklingel nutzen.',
                },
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
                return '<b>Doorman FFI</b> bekommt die Basis-Firmware: Er verbindet sich mit deinem WLAN und Smart Home, lässt sich aktualisieren und kann als Nuki Bridge dienen, hat aber noch keine Bus- und Gegensprech-Funktionen. Das Board hat keinen USB-Anschluss, zum Installieren schließt du es über seine seriellen Testpunkte an einen USB-Seriell-Adapter an.';
            }
            if(this.integration == 'mqtt') {
                return 'Die Firmware benötigt nach dem flashen noch etwas Handarbeit. Schau dir dazu bitte die Anleitung zur <a href="./mqtt#setup">MQTT Einrichtung</a> an.';
            }
            else if(this.integration == 'homekit') {
                return 'Schau dir nach dem flashen bitte die Anleitung zur <a href="./homekit#koppeln">HomeKit Kopplung</a> an.';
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
            return (variant) => `Diese Option lässt sich wegen technischer Einschränkungen leider nicht mit <b>${this.incompatible_option_name(variant)}</b> kombinieren.`;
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

# Installation und Updates <Badge type="tip" :text="pkg.version" />

Auf dieser Seite findest du alle verfügbaren Methoden, um die Doorman-Firmware zu installieren oder zu aktualisieren. Egal, ob du die Firmware zum ersten Mal flashst oder ein Update einspielst – die Anleitungen führen dich Schritt für Schritt durch den Prozess. Dazu gehören die direkte Installation per Web Serial, Updates über die Web-Oberfläche der Firmware und die Integration in das Update-System von Home Assistant.

::: tip WICHTIG
Manche **Updates können Breaking Changes mit sich bringen** — lies dir die [Changelogs](../../../en/changelog/firmware.md) immer genau durch, damit dein System auch in wichtigen Situationen zuverlässig funktioniert.  
:::

## Web Serial <Badge type="tip" text="Neueste Release-Version, keine Anpassungen" />
Verbinde deinen **Doorman S3** per USB-C und nutze den Konfigurationsassistenten unten, um die neueste Firmware direkt über Web Serial zu installieren — ideal für die erstmalige Einrichtung.

Dieser geführte Prozess sorgt für eine nahtlose Integration mit der Home Assistant API und ermöglicht es dir, zukünftige Community-Updates ganz einfach zu übernehmen.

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
                <span v-if="option.experimental" class="fw_experimental_corner" title="Experimentell"><icon-ph-flask-bold /></span>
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
                    <td><strong v-html="selected_option(s)?.name"></strong><span v-if="selected_option(s)?.experimental" class="fw_experimental_inline"><icon-ph-flask-bold class="fw_inline_icon" /> Experimentell</span></td>
                    <td><a @click="go_to(index)">Ändern</a></td>
                </tr>
            </tbody>
        </table>
        <div v-if="has_experimental" class="warning custom-block">
            <p class="custom-block-title">EXPERIMENTELL</p>
            <p>Du hast eine experimentelle Option gewählt. Sie wurde bisher kaum auf echter Hardware getestet, rechne also mit Fehlern und fehlenden Funktionen.</p>
        </div>
        <div v-if="notes" class="note custom-block">
            <p class="custom-block-title">HINWEIS</p>
            <p v-html="notes"></p>
        </div>
    </div>
    <div class="fw_wizard_nav custom-layout">
        <a class="btn alt" :class="{ hidden: step_index === 0 }" @click="go_to(step_index - 1)"><icon-mdi-chevron-left /> Zurück</a>
        <a v-if="current_step !== 'summary'" class="btn" :class="{ disabled: !can_continue }" @click="next_step()">Weiter <icon-mdi-chevron-right /></a>
        <esp-web-install-button v-else-if="valid_manifest" ref="webInstallBtn" :manifest="manifest_file">
            <button slot="activate">
                <div class="custom-layout">
                    <a class="btn">Firmware installieren oder updaten</a>
                </div>
            </button>
            <div slot="unsupported">
                <div class="danger custom-block">
                    <p class="custom-block-title">OH NEIN!</p>
                    <p>Dein Browser unterstützt leider kein Web Serial :( Bitte verwende einen Chromium-basierten Browser.</p>
                </div>
            </div>
            <div slot="not-allowed">
                <div class="danger custom-block">
                    <p class="custom-block-title">OH NEIN!</p>
                    <p>Das funktioniert mit HTTP nicht :(</p>
                </div>
            </div>
        </esp-web-install-button>
    </div>
</div>
<div v-else-if="web_serial_available === false">
    <div class="danger custom-block">
        <p class="custom-block-title">COMPUTER SAGT NEIN</p>
        <p>Da dein Browser kein Web Serial unterstützt, ist der Konfigurations Assistent leider nicht verfügbar! Bitte verwende einen Chromium-basierten Browser.</p>
    </div>
</div>

## Integrierte OTA-Updates <Badge type="tip" text="Neueste Release-Version, keine Anpassungen" />  
Die Firmware unterstützt direkt OTA-Updates – du kannst die neueste Version mit nur einem Klick installieren – schnell, einfach und stressfrei.

Wenn Doorman in Home Assistant integriert ist, erscheinen verfügbare Updates sogar direkt in deiner Update-Liste – so bleibst du noch bequemer auf dem neuesten Stand.

Zum Aktualisieren klickst du einfach auf den Button `Update` im Web-Interface der Firmware oder nutzt die Update-Liste in Home Assistant.

## ESPHome CLI / Dashboard <Badge type="warning" text="Vollständige Anpassung" />
Wenn du volle Kontrolle möchtest und eigene Sensoren, Automationen oder Funktionen hinzufügen willst, ist das der richtige Weg für dich — ideal für Power-User, die ihre Einrichtung komplett selbst gestalten wollen.

### ESPHome Dashboard
Du kannst Doorman in dein [ESPHome-Dashboard](https://my.home-assistant.io/redirect/supervisor_ingress/?addon=5c53de3b_esphome) übernehmen und eine individuell angepasste Firmware flashen.

::: warning EINSCHRÄNKUNG
Die Übernahme ins Dashboard funktioniert ausschließlich wenn die Firmware mit `Home Assistant` Smart Home Integration geflasht wurde.
:::

Die übernommene Konfiguration könnte zum Beispiel so aussehen:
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
Wenn du diese Option wählst, weißt du wahrscheinlich, was du tust – führe einfach den folgenden Befehl mit deiner YAML-Konfigurationsdatei aus.

Falls du lieber die reine MQTT-Firmware verwenden möchtest, kannst du einfach das unten bereitgestellte MQTT-Beispiel-YAML für dein Board übernehmen.

```sh
esphome run <yamlfile.yaml>
```

## Board Konfigurationsdateien

### Standard GPIO Belegung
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

Doorman FFI hat eigene Pins, siehe die [Doorman FFI Referenz](../../reference/smart-slot#gpio).

### Standard Firmware
Die Konfigurationen gelten für <b>{{ selectedSystemName }}</b>, das in der Seitenleiste gewählte System.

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

::: details Doorman S3 (2.0+) + Audio Erweiterung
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

::: details Doorman FFI (Basis-Firmware)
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

::: details Doorman S3 (2.0+) + Audio Erweiterung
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

::: details Doorman S3 (2.0+) + Audio Erweiterung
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

::: details Doorman S3 (2.0+) + Audio Erweiterung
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

::: details Doorman S3 (2.0+) + Audio Erweiterung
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
Die Konfigurationen gelten für <b>{{ selectedSystemName }}</b>, das in der Seitenleiste gewählte System.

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

::: details Doorman FFI (Basis-Firmware)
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

## Experimentelle Firmware

Du kannst auf den Entwicklungszweig wechseln, indem du die Option `Experimental Firmware` in der Doorman-Weboberfläche oder in Home Assistant aktivierst, um die neuesten Funktionen und Fehlerbehebungen zu nutzen.

::: tip HILFE GESUCHT
Bitte melde alle Probleme, die dir auffallen – dein Feedback hilft uns, die Stabilität zu verbessern und eine zuverlässige Firmware bereitzustellen.
:::


## Firmware Alternativen

### Doorman <Badge type="tip" text="Arduino Framework" />
Wenn du nach einer Firmware suchst, bei der du wirklich alles anpassen kannst wie du es magst, gibt es eine coole Alternative von [@peteh](https://github.com/peteh). Schau sie dir auf [GitHub](https://github.com/peteh/doorman) an.

::: tip
Diese Version eignet sich besonders für Entwickler oder fortgeschrittene Nutzer, die die Logik und das Verhalten ihres Doorman-Setups vollständig kontrollieren möchten.
:::
