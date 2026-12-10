import { ref } from 'vue'

// Intercom system the documentation is shown for. It is selected with the switch in
// the sidebar (components/SystemSwitch.vue) or in the dialog of the first visit, and is
// shared by all pages. Pages show system specific content with v-if="system === '...'".
export const SYSTEMS = [
    { key: 'tc-bus', name: 'TC:BUS', short: 'TC:BUS', brand: 'TCS / Koch' },
    { key: 'scs-bus', name: 'SCS:BUS', short: 'SCS:BUS', brand: 'BTicino / Legrand / Tegui' },
    { key: 'siedle-in-home-bus', name: 'SIEDLE:IN-HOME-BUS', short: 'IN-HOME-BUS', brand: 'Siedle / Jung' },
    { key: 'siedle-1n', name: 'SIEDLE:1+n', short: '1+n', brand: 'Siedle' },
    { key: 'siedle-6n', name: 'SIEDLE:6+n', short: '6+n', brand: 'Siedle' },
]

export const DEFAULT_SYSTEM = 'tc-bus'
const STORAGE_KEY = 'doorman-guide-system'

export const system = ref(DEFAULT_SYSTEM)

// True until the visitor has chosen a system once (components/SystemDialog.vue)
export const systemUnset = ref(false)

// localStorage throws when the browser blocks site data
function load() {
    try {
        return localStorage.getItem(STORAGE_KEY)
    } catch {
        return null
    }
}

function apply(value: string) {
    // The sidebar hides the pages of the other systems with this attribute (styles.css)
    document.documentElement.dataset.system = value
}

// Called once after the page is mounted, so that the server rendered page hydrates
// with the default first
export function restoreSystem() {
    const saved = load()
    if (saved && SYSTEMS.some((s) => s.key === saved)) system.value = saved
    else systemUnset.value = true
    apply(system.value)
}

export function selectSystem(value: string) {
    if (!SYSTEMS.some((s) => s.key === value)) return
    system.value = value
    systemUnset.value = false
    try {
        localStorage.setItem(STORAGE_KEY, value)
    } catch {}
    apply(value)
}
