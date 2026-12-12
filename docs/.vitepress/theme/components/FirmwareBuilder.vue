<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, ref, watch } from 'vue'
import { useData } from 'vitepress'
import { SYSTEMS, system } from '../system'

// Test page for the firmware build service, which runs next to the order service.
// The server decides which combinations exist, this page only shows them.
const API = (import.meta as any).env?.VITE_FIRMWARE_BUILD_API || 'https://order.doorman.azon.ai/firmware'
const STORAGE_KEY = 'doorman-firmware-build'
const STEPS = ['bus', 'host', 'api_variant', 'firmware', 'audio_package'] as const
type Step = typeof STEPS[number]

const { lang } = useData()
const de = computed(() => lang.value.startsWith('de'))

const t = computed(() => de.value
  ? {
      steps: { bus: 'System', host: 'Hardware', api_variant: 'Smart Home', firmware: 'Firmware', audio_package: 'Audio', values: 'Eigene Werte', build: 'Bauen' },
      groups: { device: 'Gerät', wifi: 'WLAN', mqtt: 'MQTT' },
      fields: {
        name: ['Gerätename', 'Name im Netzwerk, nur Kleinbuchstaben, Ziffern und Bindestriche.', 'doorman-s3'],
        friendly_name: ['Anzeigename', 'So heißt das Gerät in der Oberfläche und im Smart Home.', 'Doorman S3'],
        ap_password: ['Passwort des Einrichtungs-WLANs', 'Für das WLAN, das Doorman öffnet, wenn er kein Netz findet.', 'Op3n-Sesame!'],
        wifi_ssid: ['WLAN-Name', 'Doorman verbindet sich nach der Installation direkt mit diesem Netz.', ''],
        wifi_password: ['WLAN-Passwort', '', ''],
        mqtt_broker_address: ['Broker-Adresse', 'Vorbelegung, lässt sich am Gerät weiterhin ändern.', '192.168.1.10'],
        mqtt_broker_port: ['Broker-Port', '', '1883'],
        mqtt_broker_username: ['Benutzername', '', ''],
        mqtt_broker_password: ['Passwort', '', '']
      },
      valuesHint: 'Alles hier ist freiwillig. Leere Felder behalten den Standard.',
      secretsHint: 'Passwörter werden zum Bauen an den Server gesendet und stecken danach in deiner Firmware-Datei. Der Server löscht sie, sobald der Build fertig ist; in der YAML-Konfiguration stehen sie nicht.',
      tooShort: (n: number) => `Mindestens ${n} Zeichen.`,
      badFormat: 'Dieses Format ist nicht erlaubt.',
      badChars: 'Ohne $ und ohne Leerzeichen am Anfang oder Ende.',
      needs: (name: string) => `Dafür fehlt: ${name}.`,
      isSet: 'gesetzt',
      standard: 'Standard',
      titles: {
        bus: 'Welches System nutzt deine Gegensprechanlage?',
        host: 'Welche Hardware nutzt du?',
        api_variant: 'Nutzt du ein Smart-Home-System?',
        firmware: 'Welche Firmware brauchst du?',
        audio_package: 'Was soll das Audio können?',
        values: 'Möchtest du eigene Werte mitgeben?',
        build: 'Bereit zum Bauen'
      },
      descriptions: {
        bus: 'Doorman muss wissen, wie deine Gegensprechanlage kommuniziert.',
        host: 'Wähle das Board, für das die Firmware gebaut wird. Beim Doorman S3 entscheidet die Hardware-Revision.',
        api_variant: 'Das legt fest, wie sich Doorman mit deinem Smart Home verbindet.',
        firmware: 'Standard deckt die Grundfunktionen ab, die anderen Varianten bringen Extras mit.',
        audio_package: 'Die Audio Erweiterung lässt sich auf verschiedene Arten nutzen.',
        values: 'Damit ist deine Firmware schon eingerichtet, wenn du sie installierst.',
        build: 'Prüfe deine Auswahl und starte den Build. Er dauert einige Minuten.'
      },
      configuration: 'Deine Firmware',
      open: 'noch offen',
      back: 'Zurück',
      next: 'Weiter',
      unreachable: 'Der Build-Service ist gerade nicht erreichbar.',
      retry: 'Erneut versuchen',
      email: 'E-Mail-Adresse (optional)',
      emailHint: 'Du bekommst eine Nachricht, sobald die Firmware fertig ist. Die Adresse wird danach gelöscht.',
      build: 'Firmware bauen',
      sending: 'Wird gesendet …',
      queued: 'Dein Build wartet in der Warteschlange.',
      position: (n: number) => n === 1 ? 'Ein Build ist vor dir.' : `${n} Builds sind vor dir.`,
      building: 'Deine Firmware wird gebaut. Das dauert einige Minuten.',
      keepOpen: 'Du kannst die Seite schließen und später über denselben Link zurückkommen.',
      done: 'Deine Firmware ist fertig.',
      failed: 'Der Build ist fehlgeschlagen.',
      expires: (time: string) => `Download verfügbar bis ${time}.`,
      install: 'Jetzt per USB installieren',
      installText: 'Verbinde den Doorman per USB und installiere die Firmware direkt aus dem Browser.',
      noSerial: 'Dein Browser unterstützt kein Web Serial. Nutze einen Chromium-basierten Browser oder lade die Firmware herunter.',
      noHttps: 'Web Serial funktioniert nur über HTTPS.',
      installTitle: 'Direkt installieren',
      downloads: 'Oder herunterladen',
      download: 'Herunterladen',
      factory: 'Vollständige Firmware',
      factoryText: 'Für einen neuen oder leeren Doorman. Wird per USB-Kabel aufgespielt, mit dem Button oben oder einem beliebigen ESP-Flash-Tool.',
      ota: 'Update-Datei',
      otaText: 'Für einen Doorman, auf dem schon eine Firmware läuft. Du lädst sie in seiner Weboberfläche unter „OTA Update“ hoch, ganz ohne Kabel über das WLAN.',
      yamlTitle: 'YAML-Konfiguration',
      yamlText: 'Mit dieser Konfiguration kannst du dieselbe Firmware selbst mit ESPHome bauen und anpassen.',
      yamlDownload: 'YAML herunterladen',
      copy: 'Kopieren',
      copied: 'Kopiert',
      again: 'Neue Firmware zusammenstellen',
      gone: 'Dieser Build existiert nicht mehr oder ist abgelaufen.',
      link: 'Link zu diesem Build',
      log: 'Ende des Build-Protokolls'
    }
  : {
      steps: { bus: 'System', host: 'Hardware', api_variant: 'Smart Home', firmware: 'Firmware', audio_package: 'Audio', values: 'Own values', build: 'Build' },
      groups: { device: 'Device', wifi: 'Wi-Fi', mqtt: 'MQTT' },
      fields: {
        name: ['Device name', 'Name in the network, only lowercase letters, digits and hyphens.', 'doorman-s3'],
        friendly_name: ['Display name', 'What the device is called in the interface and your smart home.', 'Doorman S3'],
        ap_password: ['Password of the setup Wi-Fi', 'For the Wi-Fi Doorman opens when it finds no network.', 'Op3n-Sesame!'],
        wifi_ssid: ['Wi-Fi name', 'Doorman connects to this network right after the installation.', ''],
        wifi_password: ['Wi-Fi password', '', ''],
        mqtt_broker_address: ['Broker address', 'A default, it can still be changed on the device.', '192.168.1.10'],
        mqtt_broker_port: ['Broker port', '', '1883'],
        mqtt_broker_username: ['Username', '', ''],
        mqtt_broker_password: ['Password', '', '']
      },
      valuesHint: 'Everything here is optional. Empty fields keep the default.',
      secretsHint: 'Passwords are sent to the server for the build and are part of your firmware file afterwards. The server deletes them as soon as the build is finished; the YAML configuration does not contain them.',
      tooShort: (n: number) => `At least ${n} characters.`,
      badFormat: 'This format is not allowed.',
      badChars: 'Without $ and without spaces at the start or end.',
      needs: (name: string) => `This needs: ${name}.`,
      isSet: 'set',
      standard: 'default',
      titles: {
        bus: 'Which system does your intercom use?',
        host: 'Which hardware do you use?',
        api_variant: 'Do you use any smart home system?',
        firmware: 'Which firmware do you need?',
        audio_package: 'What should the audio do?',
        values: 'Do you want to bring your own values?',
        build: 'Ready to build'
      },
      descriptions: {
        bus: 'Doorman has to know how your intercom communicates.',
        host: 'Choose the board the firmware is built for. For a Doorman S3, the hardware revision decides.',
        api_variant: 'This decides how Doorman connects to your smart home.',
        firmware: 'Standard covers the basic features, the other variants add extras.',
        audio_package: 'The audio extension can be used in different ways.',
        values: 'This way your firmware is already set up when you install it.',
        build: 'Check your selection and start the build. It takes a few minutes.'
      },
      configuration: 'Your firmware',
      open: 'not chosen yet',
      back: 'Back',
      next: 'Next',
      unreachable: 'The build service is not reachable right now.',
      retry: 'Try again',
      email: 'Mail address (optional)',
      emailHint: 'You get a message as soon as the firmware is ready. The address is deleted afterwards.',
      build: 'Build firmware',
      sending: 'Sending …',
      queued: 'Your build is waiting in the queue.',
      position: (n: number) => n === 1 ? 'One build is ahead of you.' : `${n} builds are ahead of you.`,
      building: 'Your firmware is being built. This takes a few minutes.',
      keepOpen: 'You can close this page and come back later with the same link.',
      done: 'Your firmware is ready.',
      failed: 'The build failed.',
      expires: (time: string) => `Download available until ${time}.`,
      install: 'Install now with USB',
      installText: 'Connect your Doorman with USB and install the firmware straight from the browser.',
      noSerial: 'Your browser does not support Web Serial. Use a Chromium based browser or download the firmware.',
      noHttps: 'Web Serial only works with HTTPS.',
      installTitle: 'Install it right away',
      downloads: 'Or download it',
      download: 'Download',
      factory: 'Complete firmware',
      factoryText: 'For a new or empty Doorman. It is written with a USB cable, with the button above or any ESP flashing tool.',
      ota: 'Update file',
      otaText: 'For a Doorman that already runs a firmware. You upload it in its web interface under "OTA Update", without a cable over Wi-Fi.',
      yamlTitle: 'YAML configuration',
      yamlText: 'With this configuration you can build and customize the same firmware yourself with ESPHome.',
      yamlDownload: 'Download YAML',
      copy: 'Copy',
      copied: 'Copied',
      again: 'Configure another firmware',
      gone: 'This build does not exist any more or has expired.',
      link: 'Link to this build',
      log: 'End of the build log'
    })

// Names and short descriptions of the options. An option the server offers
// but which is missing here is shown with its key.
const LABELS: Record<Step, Record<string, { title: string, overline?: string, en?: string, de?: string }>> = {
  bus: Object.fromEntries(SYSTEMS.map((s) => [s.key, { title: s.short, overline: s.brand, en: s.details.en, de: s.details.de }])),
  host: {
    'doorman-s3-rev2': { title: 'Doorman S3 2.x.x', overline: 'Core Board' },
    'doorman-s3-rev2-audio': { title: 'Doorman S3 2.x.x + Audio', overline: 'Core Board', en: 'With the audio extension board.', de: 'Mit der Audio Erweiterung.' },
    'doorman-s3': { title: 'Doorman S3 1.x.x', overline: 'Core Board', en: 'Not for revision 1.4.0.', de: 'Nicht für Revision 1.4.0.' },
    'doorman-s3-quad': { title: 'Doorman S3 1.4.0', overline: 'Core Board' },
    'doorman-ffi': { title: 'Doorman FFI', overline: 'Smart Slot', en: 'For the Smart Slot of TCS and Koch indoor stations.', de: 'Für den Smart Slot von TCS- und Koch-Innenstationen.' },
    'esp32-s3': { title: 'ESP32-S3 (Octal)', overline: 'Generic' },
    'esp32-s3-quad': { title: 'ESP32-S3 (Quad)', overline: 'Generic' },
    'esp32': { title: 'ESP32', overline: 'Generic' }
  },
  api_variant: {
    ha: { title: 'Home Assistant' },
    mqtt: { title: 'MQTT' },
    homekit: { title: 'HomeKit' },
    custom: { title: 'Custom', en: 'Without a smart home integration.', de: 'Ohne Smart-Home-Integration.' }
  },
  firmware: {
    standard: { title: 'Standard' },
    'nuki-bridge': { title: 'Nuki Bridge', en: 'Controls a Nuki smart lock with Bluetooth.', de: 'Steuert ein Nuki Smart Lock über Bluetooth.' }
  },
  audio_package: {
    audio: { title: 'Audio', en: 'Media player on the bus audio, for tests.', de: 'Media Player auf dem Bus-Audio, zum Testen.' },
    intercom: { title: 'Intercom', en: 'Two way audio with Home Assistant.', de: 'Gegensprechen mit Home Assistant.' },
    assist: { title: 'Assist', en: 'Bus audio as microphone and speaker of the Assist pipeline.', de: 'Bus-Audio als Mikrofon und Lautsprecher der Assist-Pipeline.' }
  }
}

const options = ref<any>(null)
const unreachable = ref(false)
const selected = ref<Record<Step, string>>({ bus: '', host: '', api_variant: '', firmware: '', audio_package: '' })
const email = ref('')
const sending = ref(false)
const error = ref('')
const build = ref<any>(null)
const copied = ref(false)
let timer: ReturnType<typeof setTimeout> | undefined

// Options of a step that fit the selection of the steps before it
function choices(step: Step): string[] {
  if (!options.value) return []
  const index = STEPS.indexOf(step)
  const result: string[] = []
  for (const combination of options.value.combinations as string[][]) {
    if (STEPS.slice(0, index).every((s, i) => combination[i] === selected.value[s]) && !result.includes(combination[index])) {
      result.push(combination[index])
    }
  }
  return result
}

const visibleSteps = computed(() => STEPS.filter((step) => step !== 'audio_package' || choices(step).length > 1))

// Own values the server offers for the selection, e.g. the name of the device. Empty ones keep the default.
const customValues = ref<Record<string, string>>({})
const showValueErrors = ref(false)
const valueSpecs = computed<any[]>(() => ((options.value?.values || []) as any[])
  .filter((spec) => !spec.api_variants || spec.api_variants.includes(selected.value.api_variant)))
const valueGroups = computed(() => {
  const groups: { key: string, specs: any[] }[] = []
  for (const spec of valueSpecs.value) {
    const group = groups.find((g) => g.key === spec.group)
    if (group) group.specs.push(spec)
    else groups.push({ key: spec.group, specs: [spec] })
  }
  return groups
})
function field(key: string) {
  const [name, hint, placeholder] = (t.value.fields as Record<string, string[]>)[key] || [key, '', '']
  return { name, hint, placeholder }
}
// What is sent: only the values that fit the selection and are filled in
const filledValues = computed(() => Object.fromEntries(valueSpecs.value
  .map((spec) => [spec.key, customValues.value[spec.key] || ''])
  .filter(([, value]) => value !== '')))
// The same checks as the server, so a problem shows up next to its field
const valueErrors = computed(() => {
  const errors: Record<string, string> = {}
  for (const spec of valueSpecs.value) {
    const value = filledValues.value[spec.key]
    if (value === undefined) continue
    if (value.includes('$') || value !== value.trim()) errors[spec.key] = t.value.badChars
    else if (value.length < spec.min) errors[spec.key] = t.value.tooShort(spec.min)
    else if (spec.pattern && !new RegExp(`^(?:${spec.pattern})$`).test(value)) errors[spec.key] = t.value.badFormat
    else if (spec.requires && filledValues.value[spec.requires] === undefined) errors[spec.key] = t.value.needs(field(spec.requires).name)
  }
  return errors
})
const customLines = computed(() => valueSpecs.value
  .filter((spec) => filledValues.value[spec.key] !== undefined)
  .map((spec) => ({ key: spec.key, name: field(spec.key).name, value: spec.secret ? '••••••••' : filledValues.value[spec.key] })))

// The selection one step at a time, the last step starts the build
type WizardStep = Step | 'values' | 'build'
const wizardSteps = computed<WizardStep[]>(() => [...visibleSteps.value, ...(valueSpecs.value.length ? ['values' as const] : []), 'build'])
const stepIndex = ref(0)
const maxStep = ref(0)
const currentStep = computed<WizardStep>(() => wizardSteps.value[Math.min(stepIndex.value, wizardSteps.value.length - 1)])

function goTo(index: number, force = false) {
  if (index < 0 || index >= wizardSteps.value.length) return
  if (!force && index > maxStep.value) return
  // Own values with a problem have to be corrected first
  if (index > stepIndex.value && currentStep.value === 'values' && Object.keys(valueErrors.value).length) {
    showValueErrors.value = true
    return
  }
  stepIndex.value = index
  maxStep.value = Math.max(maxStep.value, index)
}

// A step can appear or vanish with the selection before it
watch(wizardSteps, (steps) => {
  if (stepIndex.value >= steps.length) stepIndex.value = steps.length - 1
  if (maxStep.value >= steps.length) maxStep.value = steps.length - 1
})

const valuesIndex = computed(() => wizardSteps.value.indexOf('values'))

// What is chosen so far, for the summary next to the steps
const configuration = computed(() => visibleSteps.value.map((step, index) => ({
  step,
  index,
  name: t.value.steps[step],
  value: index <= maxStep.value ? label(step, selected.value[step]).title : ''
})))

// A selection that does not fit any more falls back to the first option
function fixSelection() {
  for (const step of STEPS) {
    const available = choices(step)
    if (!available.includes(selected.value[step])) selected.value[step] = available[0] || ''
  }
}

watch(selected, fixSelection, { deep: true })

function label(step: Step, key: string) {
  const entry = LABELS[step][key] || { title: key }
  return { title: entry.title, overline: entry.overline, details: de.value ? entry.de : entry.en }
}

async function loadOptions() {
  unreachable.value = false
  try {
    const response = await fetch(`${API}/options`)
    if (!response.ok) throw new Error()
    options.value = await response.json()
    if (!selected.value.bus) selected.value.bus = system.value
    fixSelection()
  } catch {
    unreachable.value = true
  }
}

function setBuildInUrl(id: string | null) {
  const url = new URL(window.location.href)
  if (id) url.searchParams.set('build', id)
  else url.searchParams.delete('build')
  window.history.replaceState(null, '', url)
  try {
    if (id) localStorage.setItem(STORAGE_KEY, id)
    else localStorage.removeItem(STORAGE_KEY)
  } catch {}
}

async function loadBuild(id: string) {
  clearTimeout(timer)
  try {
    const response = await fetch(`${API}/builds/${encodeURIComponent(id)}`)
    if (response.status === 404) {
      build.value = null
      error.value = t.value.gone
      setBuildInUrl(null)
      return
    }
    if (!response.ok) throw new Error()
    build.value = await response.json()
    error.value = ''
  } catch {
    // Keep what is shown and try again, the service may just restart
  }
  if (!build.value || build.value.status === 'queued' || build.value.status === 'building') {
    timer = setTimeout(() => loadBuild(id), 5000)
  }
}

async function startBuild() {
  sending.value = true
  error.value = ''
  try {
    const response = await fetch(`${API}/builds`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ ...selected.value, values: filledValues.value, email: email.value.trim() || undefined, lang: de.value ? 'de' : 'en' })
    })
    const data = await response.json()
    if (!response.ok) {
      error.value = data.error || t.value.unreachable
      return
    }
    build.value = data
    email.value = ''
    // Passwords do not stay in the page
    customValues.value = {}
    showValueErrors.value = false
    setBuildInUrl(data.id)
    if (data.status === 'queued' || data.status === 'building') timer = setTimeout(() => loadBuild(data.id), 5000)
  } catch {
    error.value = t.value.unreachable
  } finally {
    sending.value = false
  }
}

function reset() {
  clearTimeout(timer)
  build.value = null
  error.value = ''
  stepIndex.value = 0
  maxStep.value = 0
  setBuildInUrl(null)
}

function fileUrl(name: string) {
  return `${API}/builds/${encodeURIComponent(build.value.id)}/${name}`
}

const buildLink = computed(() => build.value && typeof window !== 'undefined' ? window.location.href : '')

const expires = computed(() => build.value?.expires
  ? new Date(build.value.expires * 1000).toLocaleString(de.value ? 'de-DE' : 'en-GB', { dateStyle: 'medium', timeStyle: 'short' })
  : '')

const summary = computed(() => build.value
  ? STEPS.filter((step) => step !== 'audio_package' || build.value.options.host === options.value?.audio_host)
      .map((step) => label(step, build.value.options[step]).title)
      .concat(Object.values(build.value.values || {}) as string[])
      .concat(((build.value.secret_values || []) as string[]).map((key) => `${field(key).name}: ${t.value.isSet}`))
      .join(' · ')
  : '')

async function copyYaml() {
  try {
    await navigator.clipboard.writeText(build.value.yaml)
    copied.value = true
    setTimeout(() => { copied.value = false }, 2000)
  } catch {}
}

onMounted(() => {
  loadOptions()
  let id = new URL(window.location.href).searchParams.get('build')
  if (!id) {
    try { id = localStorage.getItem(STORAGE_KEY) } catch {}
  }
  if (id) {
    setBuildInUrl(id)
    loadBuild(id)
  }
})

onBeforeUnmount(() => clearTimeout(timer))
</script>

<template>
  <div class="firmware-builder">
    <!-- Status of a requested build -->
    <div v-if="build" class="firmware-builder-status">
      <div class="firmware-builder-card" :class="build.status">
        <div class="firmware-builder-card-head">
          <b><span v-if="build.status === 'building'" class="firmware-builder-spinner" />{{ build.status === 'queued' ? t.queued : build.status === 'building' ? t.building : build.status === 'done' ? t.done : t.failed }}</b>
          <span>{{ summary }}</span>
        </div>

        <template v-if="build.status === 'queued' || build.status === 'building'">
          <p><template v-if="build.position">{{ t.position(build.position) }} </template>{{ t.keepOpen }}</p>
          <p class="firmware-builder-link">{{ t.link }}: <a :href="buildLink">{{ buildLink }}</a></p>
        </template>

        <template v-else-if="build.status === 'done'">
          <div class="firmware-builder-section">
            <b>{{ t.installTitle }}</b>
            <p>{{ t.installText }}</p>
            <esp-web-install-button :manifest="fileUrl('manifest.json')">
              <button slot="activate" type="button" class="firmware-builder-button">{{ t.install }}</button>
              <div slot="unsupported" class="firmware-builder-note">{{ t.noSerial }}</div>
              <div slot="not-allowed" class="firmware-builder-note">{{ t.noHttps }}</div>
            </esp-web-install-button>
          </div>
          <div class="firmware-builder-section">
            <b>{{ t.downloads }}</b>
            <div class="firmware-builder-file">
              <div>
                <span class="firmware-builder-file-name">{{ t.factory }} <code>.factory.bin</code></span>
                <span>{{ t.factoryText }}</span>
              </div>
              <a class="firmware-builder-button alt" :href="fileUrl('firmware.factory.bin')">{{ t.download }}</a>
            </div>
            <div class="firmware-builder-file">
              <div>
                <span class="firmware-builder-file-name">{{ t.ota }} <code>.ota.bin</code></span>
                <span>{{ t.otaText }}</span>
              </div>
              <a class="firmware-builder-button alt" :href="fileUrl('firmware.ota.bin')">{{ t.download }}</a>
            </div>
          </div>
          <p v-if="expires" class="firmware-builder-link">{{ t.expires(expires) }}</p>
        </template>

        <details v-else-if="build.log">
          <summary>{{ t.log }}</summary>
          <pre class="firmware-builder-code">{{ build.log }}</pre>
        </details>
      </div>

      <h2>{{ t.yamlTitle }}</h2>
      <p>{{ t.yamlText }}</p>
      <p class="custom-layout firmware-builder-downloads">
        <a class="btn" :href="fileUrl('config.yaml')">{{ t.yamlDownload }}</a>
        <button type="button" class="btn" @click="copyYaml">{{ copied ? t.copied : t.copy }}</button>
      </p>
      <pre class="firmware-builder-code">{{ build.yaml }}</pre>

      <p class="custom-layout"><button type="button" class="btn" @click="reset">{{ t.again }}</button></p>
    </div>

    <!-- Service not reachable -->
    <div v-else-if="unreachable" class="warning custom-block">
      <p>{{ t.unreachable }}</p>
      <p class="custom-layout"><button type="button" class="btn" @click="loadOptions">{{ t.retry }}</button></p>
    </div>

    <!-- Selection, one step at a time, with what is chosen so far next to it -->
    <div v-else-if="options" class="firmware-builder-layout">
      <form class="fw_wizard firmware-builder-form" @submit.prevent="currentStep === 'build' ? startBuild() : goTo(stepIndex + 1, true)">
        <div class="stepper_box" :class="{ short: wizardSteps.length <= 5 }">
          <ol class="order_stepper">
            <li v-for="(step, index) in wizardSteps" :key="step" :class="{ active: index === stepIndex, done: index < stepIndex, reachable: index <= maxStep }" :aria-current="index === stepIndex ? 'step' : undefined" @click="goTo(index)"><span class="dot">{{ index < stepIndex ? '✓' : index + 1 }}</span><span class="label">{{ t.steps[step] }}</span></li>
          </ol>
        </div>
        <div class="wizard_intro">
          <b>{{ t.titles[currentStep] }}</b>
          <span>{{ t.descriptions[currentStep] }}</span>
        </div>
        <div v-if="error" class="danger custom-block"><p>{{ error }}</p></div>

        <div v-if="currentStep === 'values'" class="firmware-builder-values">
          <p class="firmware-builder-hint">{{ t.valuesHint }}</p>
          <fieldset v-for="group in valueGroups" :key="group.key">
            <legend>{{ t.groups[group.key] || group.key }}</legend>
            <div v-for="spec in group.specs" :key="spec.key" class="firmware-builder-field" :class="{ invalid: showValueErrors && valueErrors[spec.key] }">
              <label :for="'firmware-builder-' + spec.key">{{ field(spec.key).name }}</label>
              <input :id="'firmware-builder-' + spec.key" v-model="customValues[spec.key]" :type="spec.secret ? 'password' : 'text'" :maxlength="spec.max" :placeholder="field(spec.key).placeholder" :autocomplete="spec.secret ? 'new-password' : 'off'" autocapitalize="off" spellcheck="false">
              <span v-if="showValueErrors && valueErrors[spec.key]" class="firmware-builder-error">{{ valueErrors[spec.key] }}</span>
              <span v-else-if="field(spec.key).hint" class="firmware-builder-field-hint">{{ field(spec.key).hint }}</span>
            </div>
          </fieldset>
          <p class="firmware-builder-hint">{{ t.secretsHint }}</p>
        </div>
        <div v-else-if="currentStep !== 'build'" :key="currentStep" class="firmware_option_row" :class="{ half: choices(currentStep).length === 4 || choices(currentStep).length === 2 }">
          <label v-for="key in choices(currentStep)" :key="key" class="firmware_option">
            <input type="radio" class="reset_default" :name="'firmware_builder_' + currentStep" :value="key" v-model="selected[currentStep]">
            <span class="checkmark">
              <div v-if="label(currentStep, key).overline" class="fw_overline">{{ label(currentStep, key).overline }}</div>
              <div class="title">{{ label(currentStep, key).title }}</div>
              <div v-if="label(currentStep, key).details" class="details">{{ label(currentStep, key).details }}</div>
            </span>
          </label>
        </div>
        <template v-else>
          <table class="fw_wizard_summary">
            <tbody>
              <tr v-for="line in configuration" :key="line.step">
                <td>{{ line.name }}</td>
                <td><strong>{{ line.value }}</strong></td>
                <td><a @click="goTo(line.index)">{{ de ? 'Ändern' : 'Change' }}</a></td>
              </tr>
              <tr v-for="line in customLines" :key="line.key">
                <td>{{ line.name }}</td>
                <td><strong>{{ line.value }}</strong></td>
                <td><a @click="goTo(valuesIndex)">{{ de ? 'Ändern' : 'Change' }}</a></td>
              </tr>
            </tbody>
          </table>
          <template v-if="options.mail">
            <label class="firmware-builder-label" for="firmware-builder-email">{{ t.email }}</label>
            <input id="firmware-builder-email" v-model="email" type="email" class="firmware-builder-email" maxlength="254" autocomplete="email" placeholder="name@example.com">
            <p class="firmware-builder-hint">{{ t.emailHint }}</p>
          </template>
        </template>

        <div class="fw_wizard_nav custom-layout">
          <a class="btn alt" :class="{ hidden: stepIndex === 0 }" @click="goTo(stepIndex - 1)">‹ {{ t.back }}</a>
          <a v-if="currentStep !== 'build'" class="btn" @click="goTo(stepIndex + 1, true)">{{ t.next }} ›</a>
          <button v-else type="submit" class="btn" :disabled="sending">{{ sending ? t.sending : t.build }}</button>
        </div>
      </form>

      <aside v-if="currentStep !== 'build'" class="firmware-builder-aside">
        <b>{{ t.configuration }}</b>
        <ul>
          <li v-for="line in configuration" :key="line.step" :class="{ open: !line.value, current: line.index === stepIndex }">
            <span>{{ line.name }}</span>
            <span>{{ line.value || t.open }}</span>
          </li>
          <li v-for="line in customLines" :key="line.key" :class="{ current: currentStep === 'values' }">
            <span>{{ line.name }}</span>
            <span>{{ line.value }}</span>
          </li>
        </ul>
      </aside>
    </div>
  </div>
</template>

<style>
.firmware-builder h2 {
  margin: 32px 0 16px;
  padding-top: 0;
  border-top: none;
  font-size: 18px;
}

.firmware-builder .firmware_option_row .firmware_option .checkmark {
  min-width: 0;
  padding: 18px;
}

.firmware-builder .firmware_option_row .firmware_option .checkmark .details {
  padding-top: 4px;
  line-height: 20px;
  font-size: 13px;
}

/* Steps on the left, the configuration on the right. Too narrow for that, it follows below the steps. */
.firmware-builder-layout {
  display: grid;
  grid-template-columns: minmax(0, 1fr) 256px;
  align-items: start;
  gap: 48px;
  margin-top: 24px;
}

.firmware-builder-layout:not(:has(.firmware-builder-aside)) {
  grid-template-columns: minmax(0, 1fr);
}

.firmware-builder-layout .fw_wizard {
  min-width: 0;
  margin-top: 0;
}

/* Looks like the "On this page" outline of the other pages */
.firmware-builder-aside {
  position: sticky;
  top: calc(var(--vp-nav-height) + 32px);
  display: flex;
  flex-direction: column;
  gap: 8px;
  border-left: 1px solid var(--vp-c-divider);
  padding-left: 16px;
  font-size: 13px;
}

.firmware-builder-aside > b {
  line-height: 32px;
  font-size: 14px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.vp-doc .firmware-builder-aside ul {
  margin: 0;
  padding: 0;
  list-style: none;
}

.vp-doc .firmware-builder-aside li {
  display: flex;
  flex-direction: column;
  margin: 0;
  padding: 6px 0;
  line-height: 20px;
  border-top: 1px solid var(--vp-c-divider);
}

.vp-doc .firmware-builder-aside li:first-child {
  padding-top: 0;
  border-top: 0;
}

.firmware-builder-aside li span:first-child {
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.firmware-builder-aside li span:last-child {
  font-size: 14px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.firmware-builder-aside li.open span:last-child {
  font-weight: 400;
  color: var(--vp-c-text-3);
}

.firmware-builder-aside li.current span:first-child {
  color: var(--vp-c-brand-1);
}

@media (max-width: 1100px) {
  .firmware-builder-layout {
    grid-template-columns: minmax(0, 1fr);
    gap: 32px;
  }

  .firmware-builder-aside {
    position: static;
    border-left: 0;
    padding: 24px 0 0;
    border-top: 1px solid var(--vp-c-divider);
  }

  .vp-doc .firmware-builder-aside ul {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(150px, 1fr));
    gap: 12px 24px;
  }

  .vp-doc .firmware-builder-aside li {
    padding: 0;
    border-top: 0;
  }
}

.firmware-builder-values fieldset {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(240px, 1fr));
  gap: 16px 24px;
  margin: 0 0 24px;
  padding: 0;
  border: 0;
}

.firmware-builder-values legend {
  margin-bottom: 12px;
  padding: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.firmware-builder-field {
  display: flex;
  flex-direction: column;
  gap: 4px;
  min-width: 0;
}

.firmware-builder-field label {
  font-size: 13px;
  font-weight: 500;
  color: var(--vp-c-text-2);
}

.firmware-builder-field input {
  width: 100%;
  margin: 0;
  padding: 8px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg-soft);
  font-size: 14px;
}

.firmware-builder-field input:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}

.firmware-builder-field.invalid input {
  border-color: var(--vp-c-danger-1);
}

.firmware-builder-field-hint,
.firmware-builder-error {
  font-size: 12px;
  line-height: 18px;
  color: var(--vp-c-text-3);
}

.firmware-builder-error {
  color: var(--vp-c-danger-1);
}

.firmware-builder-values > .firmware-builder-hint:first-child {
  margin: 0 0 20px;
}

.firmware-builder-label {
  display: block;
  margin: 24px 0 8px;
  font-size: 14px;
  font-weight: 600;
}

.firmware-builder .fw_wizard_nav button.btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

/* State of a build: a card like the request on the order page, no coloured box */
.firmware-builder-card {
  display: flex;
  flex-direction: column;
  gap: 16px;
  padding: 20px 24px;
  border-radius: 12px;
  background-color: var(--vp-c-bg-soft);
}

.firmware-builder-card p {
  margin: 0;
  line-height: 24px;
  color: var(--vp-c-text-2);
}

.firmware-builder-card-head {
  display: flex;
  flex-direction: column;
  gap: 2px;
}

.firmware-builder-card-head b {
  font-size: 18px;
  line-height: 28px;
  color: var(--vp-c-text-1);
}

.firmware-builder-card.failed .firmware-builder-card-head b {
  color: var(--vp-c-danger-1);
}

.firmware-builder-card-head span {
  font-size: 13px;
  color: var(--vp-c-text-3);
}

.firmware-builder-section {
  display: flex;
  flex-direction: column;
  align-items: flex-start;
  gap: 8px;
  padding-top: 16px;
  border-top: 1px solid var(--vp-c-divider);
}

.firmware-builder-section > b {
  font-size: 14px;
  color: var(--vp-c-text-1);
}

.firmware-builder-file {
  display: flex;
  align-items: center;
  gap: 12px 24px;
  width: 100%;
  padding: 12px 16px;
  border-radius: 10px;
  background-color: var(--vp-c-bg);
}

.firmware-builder-file > div {
  flex: 1 1 0;
  min-width: 0;
  display: flex;
  flex-direction: column;
  gap: 2px;
  font-size: 13px;
  line-height: 20px;
  color: var(--vp-c-text-2);
}

.firmware-builder-file-name {
  font-size: 14px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.firmware-builder-file-name code {
  font-weight: 400;
}

.vp-doc .firmware-builder-button,
.firmware-builder esp-web-install-button button.firmware-builder-button {
  flex: none;
  display: inline-block;
  padding: 0 20px;
  border: 1px solid var(--vp-button-brand-border);
  border-radius: 20px;
  background-color: var(--vp-button-brand-bg);
  color: var(--vp-button-brand-text);
  font-size: 14px;
  font-weight: 600;
  line-height: 38px;
  text-decoration: none;
  white-space: nowrap;
  cursor: pointer;
  transition: background-color 0.25s, border-color 0.25s;
}

.vp-doc .firmware-builder-button:hover,
.firmware-builder esp-web-install-button button.firmware-builder-button:hover {
  border-color: var(--vp-button-brand-hover-border);
  background-color: var(--vp-button-brand-hover-bg);
  color: var(--vp-button-brand-hover-text);
}

.vp-doc .firmware-builder-button.alt {
  border-color: var(--vp-button-alt-border);
  background-color: var(--vp-button-alt-bg);
  color: var(--vp-button-alt-text);
}

.vp-doc .firmware-builder-button.alt:hover {
  border-color: var(--vp-button-alt-hover-border);
  background-color: var(--vp-button-alt-hover-bg);
  color: var(--vp-button-alt-hover-text);
}

.firmware-builder-note {
  font-size: 13px;
  color: var(--vp-c-warning-1);
}

@media (max-width: 640px) {
  .firmware-builder-file {
    flex-direction: column;
    align-items: flex-start;
  }
}

.firmware-builder-downloads {
  display: flex;
  flex-wrap: wrap;
  gap: 12px;
}

.firmware-builder-downloads .btn {
  text-decoration: none;
}

.firmware-builder .custom-layout .btn.alt {
  border-color: var(--vp-button-alt-border);
  color: var(--vp-button-alt-text);
  background-color: var(--vp-button-alt-bg);
}

.firmware-builder .custom-layout .btn.alt:hover {
  border-color: var(--vp-button-alt-hover-border);
  color: var(--vp-button-alt-hover-text);
  background-color: var(--vp-button-alt-hover-bg);
}

.firmware-builder-link {
  font-size: 13px;
  color: var(--vp-c-text-2);
  word-break: break-all;
}

.firmware-builder-code {
  max-height: 420px;
  overflow: auto;
  padding: 16px;
  border-radius: 8px;
  background-color: var(--vp-code-block-bg);
  font-family: var(--vp-font-family-mono);
  font-size: 13px;
  line-height: 20px;
}

.firmware-builder-email {
  width: 100%;
  max-width: 360px;
  padding: 8px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg-soft);
  font-size: 14px;
}

.firmware-builder-email:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}

.firmware-builder-hint {
  margin-top: 8px;
  font-size: 13px;
  color: var(--vp-c-text-2);
}

.firmware-builder-spinner {
  display: inline-block;
  width: 14px;
  height: 14px;
  margin-right: 8px;
  border: 2px solid var(--vp-c-divider);
  border-top-color: var(--vp-c-brand-1);
  border-radius: 50%;
  vertical-align: -2px;
  animation: firmware-builder-spin 0.8s linear infinite;
}

@keyframes firmware-builder-spin {
  to { transform: rotate(360deg); }
}

@media (prefers-reduced-motion: reduce) {
  .firmware-builder-spinner {
    animation: none;
  }
}
</style>
