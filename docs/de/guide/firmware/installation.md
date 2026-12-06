<script setup>
import { ref, watch, nextTick } from 'vue';
import { inBrowser } from 'vitepress'
import pkg from '../../../package.json';
</script>
<script>
export default {
    data() {
        return {
            baseUrl: '../../../firmware/release/',
            platform: '',
            extension: '',
            bus: 'tc-bus',
            integration: '',
            bus_options: [
                {
                    key: 'tc-bus',
                    name: 'TC:BUS',
                    icon: '',
                    iconColor: '',
                    details: 'Gegensprechanlagen von TCS, Koch und anderen Marken, die den TC:BUS nutzen. Wähle das, wenn du unsicher bist.',
                },
                {
                    key: 'scs-bus',
                    name: 'SCS:BUS',
                    icon: '',
                    iconColor: '',
                    details: 'Gegensprechanlagen von BTicino, Legrand und Tegui, die den SCS Bus nutzen. <b>Experimentell</b>, benötigt das Core Board ab Revision <code>2.3.0</code>.',
                },
                {
                    key: 'siedle-in-home-bus',
                    name: 'SIEDLE:IN-HOME-BUS',
                    icon: '',
                    iconColor: '',
                    details: 'Gegensprechanlagen von Siedle, die den In-Home-Bus nutzen. <b>Experimentell</b>.',
                },
                {
                    key: 'siedle-1n',
                    name: 'SIEDLE:1+n',
                    icon: '',
                    iconColor: '',
                    details: 'Gegensprechanlagen von Siedle mit 1+n-Technik, z.B. HTS 711 oder HTS 811. <b>Experimentell</b>, die Tür wird über das Relais geöffnet.',
                },
            ],
            variant: '',
            platform_options: [
                {
                    key: 'doorman-s3-rev2',
                    name: 'Doorman S3 <span class="VPBadge tip">2.x.x</span>',
                    icon: '',
                    iconColor: '',
                    details: 'Empfohlen für den <b>Doorman S3</b> revision <code>2.x.x</code> mit Erweiterungs Board Connector.',
                    buses: ['tc-bus', 'scs-bus', 'siedle-in-home-bus', 'siedle-1n'],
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
                    name: 'Doorman S3 <span class="VPBadge tip">1.x.x</span>',
                    icon: '',
                    iconColor: '',
                    details: 'Empfohlen für alle <b>Doorman S3</b> revison <code>1.x.x</code>, außer <code>1.4.0</code>.',
                    extensions: null
                },
                {
                    key: 'doorman-s3-quad',
                    name: 'Doorman S3 <span class="VPBadge tip">1.4.0</span>',
                    icon: '',
                    iconColor: '',
                    details: 'Nur für den <b>Doorman S3</b> revision <code>1.4.0</code> geeignet.',
                    extensions: null
                },
                {
                    key: 'esp32-s3',
                    name: 'ESP32-S3 <span class="VPBadge tip">Octal</span>',
                    icon: '',
                    iconColor: '',
                    details: 'Empfohlen für alle ESP32-S3 Boards mit mindestens 8&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32-s3-quad',
                    name: 'ESP32-S3 <span class="VPBadge tip">Quad</span>',
                    icon: '',
                    iconColor: '',
                    details: 'Empfohlen für alle ESP32-S3 Boards mit bis zu 4&nbsp;MB PSRAM.',
                    extensions: null
                },
                {
                    key: 'esp32',
                    name: 'ESP32',
                    icon: '',
                    iconColor: '',
                    details: 'Empfohlen für <b>alle ESP32-Boards ohne PSRAM</b>.',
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
            localStorage.setItem("fw_bus", newBus);
            if (!this.is_variant_allowed(this.variant)) {
                this.variant = 'standard';
            }
        },
        available_buses(newBuses, oldBuses) {
            if (!newBuses.includes(this.bus)) {
                this.bus = 'tc-bus';
            }
        },
        valid_manifest(newVariant, oldVariant) {
            this.applyWebInstallOverrides();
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
            // The other bus systems are only built for the plain core board
            if (this.extension && this.extension !== 'none') {
                return ['tc-bus'];
            }
            return this.selected_platform?.buses || ['tc-bus'];
        },
        platform_buses() {
            return this.bus_options.filter(b => this.available_buses.includes(b.key));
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
            const incompat_bus = {
                'scs-bus': ['nuki-bridge'],
                'siedle-in-home-bus': ['nuki-bridge'],
                'siedle-1n': ['nuki-bridge'],
            };
            const incompat_extension = {
                audio: ['nuki-bridge'],
            };
            return (variant) => {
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
        web_serial_available() {
            if(inBrowser) {
                return navigator.serial != undefined;
            }
            return false;
        }
    },
    methods: {
        async applyWebInstallOverrides() {
            await this.$nextTick();

            const button = this.$refs.webInstallBtn;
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
        if (!this.platform && localStorage.getItem("fw_platform") != null) {
            this.platform = localStorage.getItem("fw_platform");
        }
        if (!this.integration && localStorage.getItem("fw_integration") != null) {
            this.integration = localStorage.getItem("fw_integration");
        }
        if (localStorage.getItem("fw_bus") != null && this.bus_options.find(b => b.key === localStorage.getItem("fw_bus"))) {
            this.bus = localStorage.getItem("fw_bus");
        }
        if (!this.variant && localStorage.getItem("fw_variant") != null) {
            this.variant = localStorage.getItem("fw_variant");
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

<div v-if="web_serial_available">
    <h5 class="firmware_title_row"><icon-ph-cpu-bold /> Welche Hardware nutzt du?</h5>
    <div class="firmware_option_row">
        <label class="firmware_option" v-for="fw_platform in platform_options" :key="fw_platform.key">
            <input type="radio" class="reset_default" v-model="platform" :value="fw_platform.key">
            <span class="checkmark">
                <div class="icon" v-if="fw_platform.icon" v-html="fw_platform.icon"></div>
                <div class="title" v-html="fw_platform.name"></div>
                <div class="details" v-html="fw_platform.details"></div>
            </span>
        </label>
    </div>
    <div v-if="platform_extensions">
        <h5 class="firmware_title_row"><icon-mdi-package-variant-plus /> Hast du ein Erweiterungs Board?</h5>
        <div class="firmware_option_row">
            <label class="firmware_option" v-for="fw_extension in platform_extensions" :key="fw_extension.key">
                <input type="radio" class="reset_default" v-model="extension" :value="fw_extension.key">
                <span class="checkmark">
                    <div class="icon" v-if="fw_extension.icon" v-html="fw_extension.icon"></div>
                    <div class="title" v-html="fw_extension.name"></div>
                    <div class="details" v-html="fw_extension.details"></div>
                </span>
            </label>
        </div>
    </div>
    <div v-if="platform && platform_buses.length > 1">
        <h5 class="firmware_title_row"><icon-mdi-transit-connection-variant /> Welches Bussystem nutzt deine Gegensprechanlage?</h5>
        <div class="firmware_option_row">
            <label class="firmware_option" v-for="fw_bus in platform_buses" :key="fw_bus.key">
                <input type="radio" class="reset_default" v-model="bus" :value="fw_bus.key">
                <span class="checkmark">
                    <div class="icon" v-if="fw_bus.icon" v-html="fw_bus.icon"></div>
                    <div class="title" v-html="fw_bus.name"></div>
                    <div class="details" v-html="fw_bus.details"></div>
                </span>
            </label>
        </div>
    </div>
    <div v-if="platform">
        <h5 class="firmware_title_row"><icon-ic-round-other-houses /> Nutzt du irgendein Smart Home System?</h5>
        <div class="firmware_option_row">
            <label class="firmware_option" v-for="fw_integration in integration_options" :key="fw_integration.key">
                <input type="radio" class="reset_default" v-model="integration" :value="fw_integration.key">
                <span class="checkmark">
                    <div class="icon" :style="{ 'background-color': fw_integration.iconColor }" v-if="fw_integration.icon" v-html="fw_integration.icon"></div>
                    <div class="title" v-html="fw_integration.name"></div>
                    <div class="details" v-html="fw_integration.details"></div>
                </span>
            </label>
        </div>
    </div>
    <div v-if="integration">
        <h5 class="firmware_title_row"><icon-mdi-package-variant-plus /> Darf's vielleicht etwas mehr sein?</h5>
        <div class="firmware_option_row">
            <label class="firmware_option" v-for="fw_variant in variant_options" :key="fw_variant.key">
                <input type="radio" class="reset_default" :disabled="!is_variant_allowed(fw_variant.key)" v-model="variant" :value="fw_variant.key">
                <span class="checkmark">
                    <div class="icon" v-if="fw_variant.icon" v-html="fw_variant.icon"></div>
                    <div class="title" v-html="fw_variant.name"></div>
                    <div class="details" v-html="is_variant_allowed(fw_variant.key) ? fw_variant.details : variant_incompatibility_message(fw_variant.key)"></div>
                </span>
            </label>
        </div>
    </div>
    <div v-if="valid_manifest">
        <h5 class="firmware_title_row"><icon-line-md-uploading-loop /> Jetzt wird geflasht – und zwar mit Stil!</h5>
        <div v-if="notes" class="note custom-block">
            <p class="custom-block-title">HINWEIS</p>
            <p v-html="notes"></p>
        </div>
        <esp-web-install-button ref="webInstallBtn" :manifest="manifest_file">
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
<div v-else>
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
```yaml
<!--@include: ../../../../firmware/configurations/doorman-s3-rev2.ha.standard.master.yaml-->
```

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
| SCS:BUS RX (2.3.0+) | GPIO 12     | /             | /        | /        |
| SCS:BUS TX (2.3.0+) | GPIO 38     | /             | /        | /        |
| Relay          | GPIO 42       | GPIO 42       | GPIO 42  | GPIO 21  |
| External Button| GPIO 40       | GPIO 41       | GPIO 41  | GPIO 20  |

### Standard Firmware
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

### Nuki Bridge Firmware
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
