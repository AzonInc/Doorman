<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import axios from 'axios'
import { VPButton } from 'vitepress/theme'

// Shop settings of the order management: products, stock, shipping, payment and the announcement.
// The lists only show, editing happens in a dialog on a copy, so closing it discards the changes.
const emit = defineEmits<{ (e: 'changed'): void }>()

const api = axios.create({ withCredentials: true, baseURL: 'https://order.doorman.azon.ai' })

interface Product { key: string, name: string, price: number, available: boolean, components: Record<string, number> }
interface ShippingOption { key: string, name: string, price: number, max_items: number, isNew?: boolean }
interface Country { key: string, name: string }
interface Region { key: string, options: ShippingOption[], countries: Country[] }
interface PaymentOption { key: string, name: string, enabled: boolean }
interface StockItem { key: string, name: string, stock: number, reserved: number, available_units: number, date: string }

const TABS = [
  { key: 'products', label: 'Products & Stock' },
  { key: 'shipping', label: 'Shipping' },
  { key: 'payment', label: 'Payment' },
  { key: 'announcement', label: 'Announcement' }
] as const
const REGION_NAMES: Record<string, string> = { DE: 'Germany', CH: 'Switzerland', EU: 'Europe', INT: 'International' }

const tab = ref<typeof TABS[number]['key']>('products')
const loading = ref(true)
const loadError = ref('')
const saving = ref('')
// Message of the card that was saved last: { id, text, error }
const message = reactive({ id: '', text: '', error: false })

const baseComponents = ref<{ key: string, name: string }[]>([])
const products = ref<Product[]>([])
const regions = ref<Region[]>([])
const paymentOptions = ref<PaymentOption[]>([])
const stock = ref<StockItem[]>([])
const announcement = ref('')
// State on the server, to see what was changed
const saved = reactive<Record<string, string>>({})

const newCountry = reactive({ key: '', name: '' })

const snapshot = (value: unknown) => JSON.stringify(value)
const productState = (p: Product) => snapshot({ name: p.name, price: Number(p.price), components: cleanComponents(p) })
const regionState = (r: Region) => snapshot({
  options: r.options.map((o) => ({ key: o.key, name: o.name, price: Number(o.price), max_items: Number(o.max_items) })),
  countries: r.countries
})
const isDirty = (id: string, state: string) => saved[id] !== state

/** Local date as YYYY-MM-DD, the format of a date field */
function dateValue(date: Date) {
  const pad = (n: number) => String(n).padStart(2, '0')
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())}`
}

/** Stock and announcement come from the public product list, which also has the reserved units */
async function loadStock(stockOnly = false) {
  const { data } = await api.get('/products')
  stock.value = (data.components || []).map((c: any) => ({
    key: c.key,
    name: c.name,
    stock: c.stock,
    reserved: c.reserved,
    available_units: c.available_units,
    date: dateValue(c.available_timestamp ? new Date(c.available_timestamp * 1000) : new Date())
  }))
  if (!stockOnly) {
    announcement.value = data.availability_extra_text || ''
    saved.announcement = announcement.value
  }
}

/** Components with a quantity, an empty or zero field means the product does not contain it */
function cleanComponents(product: Product) {
  return Object.fromEntries(Object.entries(product.components).filter(([, quantity]) => Number(quantity) > 0).map(([key, quantity]) => [key, Number(quantity)]))
}

function errorText(error: any) {
  if (error?.response?.status === 404) return 'The order service does not support this yet.'
  return error?.response?.data?.error || 'Something went wrong.'
}

let messageTimer: ReturnType<typeof setTimeout> | undefined

/** A confirmation disappears again, an error stays until the next action */
function show(id: string, text: string, error = false) {
  clearTimeout(messageTimer)
  Object.assign(message, { id, text, error })
  if (!error) messageTimer = setTimeout(() => Object.assign(message, { id: '', text: '' }), 3000)
}

async function load() {
  loading.value = true
  loadError.value = ''
  try {
    const { data } = await api.get('/admin/catalog')
    baseComponents.value = data.base_components
    products.value = data.products
    regions.value = data.shipping_regions
    paymentOptions.value = data.payment_options
    await loadStock()
  } catch (error) {
    loadError.value = errorText(error)
  } finally {
    loading.value = false
  }
}

async function save(id: string, action: () => Promise<void>, done: string) {
  saving.value = id
  try {
    await action()
    show(id, done)
    emit('changed')
  } catch (error) {
    show(id, errorText(error), true)
  } finally {
    saving.value = ''
  }
}

// Dialogs
const productDraft = ref<Product | null>(null)
const regionDraft = ref<Region | null>(null)
const stockDraft = ref<{ key: string, name: string, add: number | null, date: string, savedDate: string } | null>(null)
const dialogError = ref('')

/** What a product consists of, as text */
function contents(product: Product) {
  const parts = Object.entries(cleanComponents(product)).map(([key, quantity]) => `${quantity} × ${baseComponents.value.find((c) => c.key === key)?.name || key}`)
  return parts.length ? parts.join(', ') : 'No components'
}

/**
 * Components that keep a product from being offered although it is switched on:
 * a product is not offered while one of its components is switched off as a product of its own.
 */
function blockedBy(product: Product) {
  if (!product.available) return []
  return Object.keys(cleanComponents(product))
    .filter((key) => key !== product.key && products.value.some((other) => other.key === key && !other.available))
    .map((key) => baseComponents.value.find((c) => c.key === key)?.name || key)
}

function editProduct(product: Product) {
  dialogError.value = ''
  productDraft.value = JSON.parse(JSON.stringify(product))
}

function editStock(item: StockItem) {
  dialogError.value = ''
  stockDraft.value = { key: item.key, name: item.name, add: null, date: item.date, savedDate: item.date }
}

/** Saves a dialog: it stays open with the error when something fails */
async function saveDialog(id: string, action: () => Promise<void>) {
  saving.value = 'dialog'
  dialogError.value = ''
  try {
    await action()
    productDraft.value = null
    stockDraft.value = null
    regionDraft.value = null
    show(id, 'Saved')
    emit('changed')
  } catch (error) {
    dialogError.value = errorText(error)
  } finally {
    saving.value = ''
  }
}

function saveProduct() {
  const draft = productDraft.value
  if (!draft) return
  return saveDialog('product:' + draft.key, async () => {
    const changes = { name: draft.name, price: Number(draft.price), components: cleanComponents(draft) }
    await api.put(`/admin/products/${draft.key}`, changes)
    Object.assign(products.value.find((p) => p.key === draft.key) || {}, changes)
  })
}

function saveStock() {
  const draft = stockDraft.value
  if (!draft) return
  return saveDialog('stock:' + draft.key, async () => {
    if (Number(draft.add) > 0) await api.post(`/product/${draft.key}/increase`, { amount: Number(draft.add) })
    if (draft.date && draft.date !== draft.savedDate) {
      await api.post(`/product/${draft.key}/availability`, { timestamp: Math.floor(new Date(draft.date + 'T00:00:00').getTime() / 1000) })
    }
    await loadStock(true)
  })
}

const productChanged = computed(() => {
  const draft = productDraft.value
  const current = draft && products.value.find((p) => p.key === draft.key)
  return !!draft && !!current && productState(draft) !== productState(current)
})
const stockChanged = computed(() => !!stockDraft.value && (Number(stockDraft.value.add) > 0 || (!!stockDraft.value.date && stockDraft.value.date !== stockDraft.value.savedDate)))

function toggleProduct(product: Product) {
  const available = !product.available
  return save('product:' + product.key, async () => {
    await api.post(`/product/${product.key}/toggle-available`, { available })
    product.available = available
  }, available ? 'Enabled' : 'Disabled')
}

function editRegion(r: Region) {
  dialogError.value = ''
  Object.assign(newCountry, { key: '', name: '' })
  regionDraft.value = JSON.parse(JSON.stringify(r))
}

function saveRegion() {
  const draft = regionDraft.value
  if (!draft) return
  return saveDialog('region:' + draft.key, async () => {
    const { data } = await api.put(`/admin/shipping-regions/${draft.key}`, {
      options: draft.options.map(({ key, name, price, max_items }) => ({ key, name, price, max_items })),
      countries: draft.countries
    })
    Object.assign(regions.value.find((r) => r.key === draft.key) || {}, { options: data.options, countries: data.countries })
  })
}

const regionChanged = computed(() => {
  const draft = regionDraft.value
  const current = draft && regions.value.find((r) => r.key === draft.key)
  return !!draft && !!current && regionState(draft) !== regionState(current)
})

function addOption(r: Region) {
  r.options.push({ key: '', name: '', price: 0, max_items: 0, isNew: true })
}

/** A new option gets its key from its name, the key is what orders store */
function nameOption(option: ShippingOption) {
  if (option.isNew) option.key = option.name.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_|_$/g, '').slice(0, 32)
}

function addCountry(r: Region) {
  const key = newCountry.key.trim().toUpperCase()
  const name = newCountry.name.trim()
  dialogError.value = ''
  if (!/^[A-Z]{2}$/.test(key) || !name) return void (dialogError.value = 'A country needs a two letter code and a name.')
  const taken = r.countries.some((c) => c.key === key) || regions.value.some((other) => other.key !== r.key && other.countries.some((c) => c.key === key))
  if (taken) return void (dialogError.value = `${key} is in a region already.`)
  r.countries.push({ key, name })
  r.countries.sort((a, b) => a.name.localeCompare(b.name))
  Object.assign(newCountry, { key: '', name: '' })
}

function togglePayment(option: PaymentOption) {
  const enabled = !option.enabled
  return save('payment:' + option.key, async () => {
    await api.put(`/admin/payment-options/${option.key}`, { enabled })
    option.enabled = enabled
  }, enabled ? 'Enabled' : 'Disabled')
}

function saveAnnouncement() {
  return save('announcement', async () => {
    await api.post('/settings/announcement', { value: announcement.value })
    saved.announcement = announcement.value
  }, 'Saved')
}

onMounted(load)
</script>

<template>
  <div class="shop-settings">
    <div class="shop-tabs" role="tablist">
      <button v-for="t in TABS" :key="t.key" type="button" role="tab" :aria-selected="tab === t.key" :class="{ active: tab === t.key }" @click="tab = t.key">{{ t.label }}</button>
    </div>

    <p v-if="loading" class="shop-hint">Loading…</p>
    <div v-else-if="loadError" class="danger custom-block">
      <p>{{ loadError }}</p>
      <VPButton theme="alt" type="button" text="Try again" @click="load" />
    </div>

    <!-- Products and stock -->
    <template v-else-if="tab === 'products'">
      <div class="shop-group">
        <b>Stock</b>
        <span>Counted per component. Reserved units belong to open orders.</span>
      </div>
      <div class="shop-list">
        <div v-for="item in stock" :key="item.key" class="shop-card">
          <div class="shop-card-header">
            <div class="shop-title">
              <div class="shop-name">{{ item.name }} <Badge :type="item.available_units > 0 ? 'tip' : 'danger'" :text="item.available_units + ' available'" /></div>
              <div class="shop-meta">
                <span>{{ item.stock }} in stock</span>
                <span>{{ item.reserved }} reserved</span>
                <span v-if="item.available_units <= 0">Restock {{ new Date(item.date + 'T00:00:00').toLocaleDateString('de-DE') }}</span>
              </div>
            </div>
            <div class="shop-actions">
              <span v-if="message.id === 'stock:' + item.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
              <VPButton theme="alt" type="button" text="Update" @click="editStock(item)" />
            </div>
          </div>
        </div>
      </div>

      <div class="shop-group">
        <b>Products</b>
        <span>Name and price appear in the mails and on the order page. A product is also not offered while one of its components is switched off.</span>
      </div>
      <div class="shop-list">
        <div v-for="product in products" :key="product.key" class="shop-card">
          <div class="shop-card-header">
            <div class="shop-title">
              <div class="shop-name">
                {{ product.name || product.key }}
                <Badge v-if="blockedBy(product).length" type="warning" text="Blocked" />
                <Badge v-else :type="product.available ? 'tip' : 'danger'" :text="product.available ? 'Offered' : 'Hidden'" />
              </div>
              <div class="shop-meta">
                <span class="shop-price">{{ Number(product.price || 0).toFixed(2) }} €</span>
                <span>{{ contents(product) }}</span>
              </div>
              <div v-if="blockedBy(product).length" class="shop-meta shop-blocked">Not offered because {{ blockedBy(product).join(' and ') }} {{ blockedBy(product).length === 1 ? 'is' : 'are' }} switched off.</div>
            </div>
            <div class="shop-actions">
              <span v-if="message.id === 'product:' + product.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
              <label class="shop-switch" :title="product.available ? 'Offered on the order page' : 'Not offered'">
                <input type="checkbox" :checked="product.available" :disabled="!!saving" @change="toggleProduct(product)">
                <span class="shop-slider"></span>
              </label>
              <VPButton theme="alt" type="button" text="Edit" @click="editProduct(product)" />
            </div>
          </div>
        </div>
      </div>
    </template>

    <!-- Announcement -->
    <template v-else-if="tab === 'announcement'">
      <div class="shop-card">
        <div class="shop-card-header">
          <div class="shop-title">
            <div class="shop-name">Announcement</div>
            <div class="shop-meta"><span>Shown to customers on the order page when nothing is available to order.</span></div>
          </div>
          <div class="shop-actions">
            <span v-if="message.id === 'announcement'" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
            <VPButton type="button" text="Save" :disabled="!!saving || !isDirty('announcement', announcement)" @click="saveAnnouncement" />
          </div>
        </div>
        <textarea v-model="announcement" rows="4" placeholder="e.g. The first batch of revision 2.x.x is currently in production."></textarea>
      </div>
    </template>

    <!-- Shipping -->
    <template v-else-if="tab === 'shipping'">
      <p class="shop-hint">Every region has its own shipping options and countries. The names of the options are used in the order management, the order page has its own texts.</p>
      <div class="shop-list">
        <div v-for="r in regions" :key="r.key" class="shop-card">
          <div class="shop-card-header">
            <div class="shop-title">
              <div class="shop-name">{{ REGION_NAMES[r.key] || r.key }}</div>
              <div class="shop-meta">
                <span>{{ r.options.length }} {{ r.options.length === 1 ? 'option' : 'options' }}</span>
                <span>{{ r.countries.length }} {{ r.countries.length === 1 ? 'country' : 'countries' }}</span>
              </div>
            </div>
            <div class="shop-actions">
              <span v-if="message.id === 'region:' + r.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
              <VPButton theme="alt" type="button" text="Edit" @click="editRegion(r)" />
            </div>
          </div>
          <div class="shop-details">
            <div class="shop-section">
              <b>Shipping options</b>
              <div class="shop-lines">
                <div v-for="option in r.options" :key="option.key">
                  <span>{{ option.name }}<small v-if="option.max_items > 0"> · up to {{ option.max_items }} {{ option.max_items === 1 ? 'item' : 'items' }}</small></span>
                  <span>{{ Number(option.price || 0).toFixed(2) }} €</span>
                </div>
              </div>
            </div>
            <div class="shop-section">
              <b>Countries</b>
              <div class="shop-text">{{ r.countries.map((c) => c.name).join(', ') }}</div>
            </div>
          </div>
        </div>
      </div>
    </template>

    <!-- Payment -->
    <template v-else>
      <p class="shop-hint">Switch off a payment option to hide it on the order page. Orders that already use it are not affected.</p>
      <div v-for="option in paymentOptions" :key="option.key" class="shop-card">
        <div class="shop-card-header shop-card-header-only">
          <div class="shop-title">
            <div class="shop-name">{{ option.name }} <Badge :type="option.enabled ? 'tip' : 'danger'" :text="option.enabled ? 'Offered' : 'Hidden'" /></div>
            <div class="shop-meta"><span>{{ option.key }}</span></div>
          </div>
          <div class="shop-actions">
            <span v-if="message.id === 'payment:' + option.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
            <label class="shop-switch">
              <input type="checkbox" :checked="option.enabled" :disabled="!!saving" @change="togglePayment(option)">
              <span class="shop-slider"></span>
            </label>
          </div>
        </div>
      </div>
    </template>

    <ContactModal :show="!!stockDraft" @close="stockDraft = null">
      <template #header>
        <h3>{{ stockDraft?.name }}</h3>
      </template>
      <template #body>
        <form v-if="stockDraft" id="shop-stock-form" class="shop-dialog" @submit.prevent="saveStock">
          <label class="shop-field">
            <span>Add stock</span>
            <input v-model.number="stockDraft.add" type="number" min="1" step="1" placeholder="0">
            <small>Units that arrived. They are added to the current stock.</small>
          </label>
          <label class="shop-field">
            <span>Restock date</span>
            <input v-model="stockDraft.date" type="date">
            <small>Shown on the order page while the component is sold out.</small>
          </label>
          <p v-if="dialogError" class="shop-message error">{{ dialogError }}</p>
        </form>
      </template>
      <template #footer>
        <VPButton theme="alt" type="button" text="Cancel" @click="stockDraft = null" />
        <VPButton type="button" text="Save" :disabled="!!saving || !stockChanged" @click="saveStock" />
      </template>
    </ContactModal>

    <ContactModal :show="!!regionDraft" @close="regionDraft = null">
      <template #header>
        <h3>Shipping to {{ regionDraft ? REGION_NAMES[regionDraft.key] || regionDraft.key : '' }}</h3>
      </template>
      <template #body>
        <div v-if="regionDraft" class="shop-dialog shop-dialog-wide">
          <div class="shop-field">
            <span>Shipping options</span>
            <div class="shop-options">
              <div class="shop-option shop-option-head">
                <span>Name</span><span>Price (€)</span><span>Max. items</span><span></span>
              </div>
              <div v-for="(option, index) in regionDraft.options" :key="index" class="shop-option">
                <input v-model="option.name" type="text" maxlength="100" placeholder="e.g. DHL Paket" aria-label="Name" @input="nameOption(option)">
                <input v-model.number="option.price" type="number" min="0" step="0.01" aria-label="Price">
                <input v-model.number="option.max_items" type="number" min="0" aria-label="Maximum items, 0 for no limit">
                <button type="button" class="shop-remove" title="Remove this option" :disabled="regionDraft.options.length <= 1" @click="regionDraft.options.splice(index, 1)">×</button>
              </div>
            </div>
            <div><VPButton theme="alt" type="button" text="Add option" @click="addOption(regionDraft)" /></div>
            <small>Max. items limits how many items fit into an option, 0 means no limit.</small>
          </div>
          <div class="shop-field">
            <span>Countries</span>
            <div class="shop-chips">
              <span v-for="(country, index) in regionDraft.countries" :key="country.key" class="shop-chip">
                {{ country.name }} <small>{{ country.key }}</small>
                <button type="button" :title="'Remove ' + country.name" :disabled="regionDraft.countries.length <= 1" @click="regionDraft.countries.splice(index, 1)">×</button>
              </span>
            </div>
            <form class="shop-add-country" @submit.prevent="addCountry(regionDraft)">
              <input v-model="newCountry.key" type="text" maxlength="2" placeholder="Code" aria-label="Two letter country code">
              <input v-model="newCountry.name" type="text" maxlength="100" placeholder="Country name" aria-label="Country name">
              <VPButton theme="alt" text="Add country" />
            </form>
          </div>
          <p v-if="dialogError" class="shop-message error">{{ dialogError }}</p>
        </div>
      </template>
      <template #footer>
        <VPButton theme="alt" type="button" text="Cancel" @click="regionDraft = null" />
        <VPButton type="button" text="Save" :disabled="!!saving || !regionChanged" @click="saveRegion" />
      </template>
    </ContactModal>

    <ContactModal :show="!!productDraft" @close="productDraft = null">
      <template #header>
        <h3>Edit product</h3>
      </template>
      <template #body>
        <form v-if="productDraft" class="shop-dialog" @submit.prevent="saveProduct">
          <div class="shop-dialog-row">
            <label class="shop-field">
              <span>Name</span>
              <input v-model="productDraft.name" type="text" maxlength="100">
            </label>
            <label class="shop-field shop-field-price">
              <span>Price (€)</span>
              <input v-model.number="productDraft.price" type="number" min="0" step="0.01">
            </label>
          </div>
          <div class="shop-field">
            <span>Contains</span>
            <label v-for="component in baseComponents" :key="component.key" class="shop-part" :class="{ used: Number(productDraft.components[component.key]) > 0 }">
              <input v-model.number="productDraft.components[component.key]" type="number" min="0" max="100" placeholder="0">
              <span>× {{ component.name }}</span>
            </label>
            <small>The components decide which stock the product uses.</small>
          </div>
          <p v-if="dialogError" class="shop-message error">{{ dialogError }}</p>
        </form>
      </template>
      <template #footer>
        <VPButton theme="alt" type="button" text="Cancel" @click="productDraft = null" />
        <VPButton type="button" text="Save" :disabled="!!saving || !productChanged" @click="saveProduct" />
      </template>
    </ContactModal>
  </div>
</template>

<style scoped>
.shop-settings {
  container-type: inline-size;
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.shop-tabs {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
}

.shop-tabs {
  padding: 4px;
  border-radius: 12px;
  background-color: var(--vp-c-bg-soft);
}

.shop-tabs button {
  flex: 1;
  padding: 6px 14px;
  border-radius: 8px;
  font-size: 14px;
  font-weight: 500;
  color: var(--vp-c-text-2);
  transition: color .25s, background-color .25s;
}

.shop-tabs button.active {
  color: var(--vp-c-text-1);
  background-color: var(--vp-c-bg);
  box-shadow: var(--vp-shadow-1);
}

.shop-hint {
  margin: 0;
  line-height: 20px;
  font-size: 13px;
  font-weight: 400;
  color: var(--vp-c-text-2);
}

/* Cards follow the rows of the order list: soft card, title with badge and meta line, tinted sections */
.shop-card {
  display: flex;
  flex-direction: column;
  gap: 15px;
  padding: 15px;
  border-radius: 12px;
  background-color: var(--vp-c-bg-soft);
  color: var(--vp-c-text-2);
}

/* The actions keep their place at the right, a long title wraps inside its own column */
.shop-card-header {
  display: flex;
  align-items: center;
  gap: 15px;
}

.shop-title {
  display: flex;
  flex: 1 1 0;
  flex-direction: column;
  gap: 2px;
  min-width: 0;
}

.shop-name {
  line-height: 24px;
  font-size: var(--vp-custom-block-font-size);
  font-weight: 600;
  text-transform: uppercase;
  color: var(--vp-c-text-1);
}

.shop-name :deep(.VPBadge) {
  padding: 0 5px;
  line-height: 17px;
  font-size: 11px;
  text-transform: none;
}

.shop-meta {
  display: flex;
  flex-wrap: wrap;
  gap: 0 12px;
  line-height: 20px;
  font-size: var(--vp-custom-block-font-size);
  color: var(--vp-c-text-3);
}

.shop-blocked {
  color: var(--vp-c-warning-1);
}

.shop-meta .shop-price {
  font-weight: 500;
  color: var(--vp-c-text-2);
}

.shop-actions {
  display: flex;
  flex: none;
  align-items: center;
  gap: 12px;
  max-width: 60%;
}

.shop-details {
  display: flex;
  flex-wrap: wrap;
  gap: 15px;
}

.shop-section {
  display: flex;
  flex: 1 1 180px;
  flex-direction: column;
  gap: 10px;
  min-width: 0;
  padding: 12px;
  border-radius: 10px;
  background-color: var(--vp-custom-block-info-bg);
}

.shop-section > b {
  line-height: 14px;
  font-size: 14px;
  color: var(--vp-c-text-1);
}

/* Heading of a list */
.shop-group {
  display: flex;
  flex-direction: column;
  margin-top: 6px;
}

.shop-group b {
  font-size: 16px;
  color: var(--vp-c-text-1);
}

.shop-group span {
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.shop-list {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(min(100%, 440px), 1fr));
  gap: 12px;
}

/* Dialogs */
.shop-dialog {
  display: flex;
  flex-direction: column;
  gap: 16px;
  width: 440px;
  max-width: 100%;
}

.shop-dialog p {
  margin: 0;
  text-align: left;
}

.shop-dialog-row {
  display: flex;
  gap: 12px;
}

.shop-field {
  display: flex;
  flex: 1 1 auto;
  flex-direction: column;
  gap: 6px;
  min-width: 0;
}

.shop-field-price {
  flex: 0 0 120px;
}

.shop-field > span:first-child {
  font-size: 13px;
  font-weight: 500;
  color: var(--vp-c-text-1);
}

.shop-field small {
  line-height: 18px;
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.shop-part {
  display: flex;
  align-items: center;
  gap: 10px;
  font-size: 14px;
  color: var(--vp-c-text-3);
}

.shop-part.used {
  color: var(--vp-c-text-1);
}

.shop-settings .shop-part input[type='number'] {
  flex: none;
  width: 72px;
}

.shop-dialog-wide {
  width: 600px;
}

/* Read only lines inside a section */
.shop-lines {
  display: flex;
  flex-direction: column;
  gap: 2px;
  font-size: 14px;
}

.shop-lines div {
  display: flex;
  justify-content: space-between;
  gap: 12px;
  line-height: 20px;
}

.shop-lines div span:last-child {
  flex: none;
  font-weight: 500;
  color: var(--vp-c-text-1);
}

.shop-lines small {
  color: var(--vp-c-text-3);
}

.shop-text {
  line-height: 20px;
  font-size: 14px;
}

.shop-settings textarea {
  height: auto;
  min-height: 100px;
  resize: vertical;
}

.shop-settings input[type='text'],
.shop-settings input[type='date'],
.shop-settings textarea,
.shop-settings input[type='number'] {
  width: 100%;
  height: 40px;
  padding: 10px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg);
  font-family: inherit;
  font-size: 14px;
  transition: border-color .25s;
}

.shop-settings input[type='text']:hover,
.shop-settings input[type='date']:hover,
.shop-settings input[type='date']:focus,
.shop-settings textarea:hover,
.shop-settings textarea:focus,
.shop-settings input[type='number']:hover,
.shop-settings input[type='text']:focus,
.shop-settings input[type='number']:focus {
  border-color: var(--vp-button-brand-active-bg);
  outline: none;
}

.shop-options {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.shop-option {
  display: grid;
  grid-template-columns: minmax(0, 3fr) minmax(0, 1fr) minmax(0, 1fr) 32px;
  align-items: center;
  gap: 8px;
}

.shop-option-head {
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.shop-remove,
.shop-chip button {
  border-radius: 50%;
  line-height: 1;
  color: var(--vp-c-text-3);
  transition: color .25s, background-color .25s;
}

.shop-remove {
  width: 32px;
  height: 32px;
  font-size: 20px;
}

.shop-remove:hover:not(:disabled),
.shop-chip button:hover:not(:disabled) {
  color: var(--vp-c-danger-1);
  background-color: var(--vp-c-danger-soft);
}

.shop-remove:disabled,
.shop-chip button:disabled {
  opacity: 0.3;
  cursor: not-allowed;
}

.shop-chips {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
}

.shop-chip {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  padding: 2px 4px 2px 12px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 20px;
  background-color: var(--vp-c-bg);
  font-size: 13px;
}

.shop-chip small {
  color: var(--vp-c-text-3);
}

.shop-chip button {
  width: 22px;
  height: 22px;
  font-size: 16px;
}

.shop-add-country {
  display: grid;
  grid-template-columns: 80px minmax(0, 1fr) auto;
  align-items: center;
  gap: 8px;
}

.shop-message {
  min-width: 0;
  line-height: 18px;
  text-align: right;
  font-size: 13px;
  color: var(--vp-c-tip-1);
}

.shop-message.error {
  color: var(--vp-c-danger-1);
}

.shop-switch {
  position: relative;
  display: inline-block;
  flex-shrink: 0;
  width: 42px;
  height: 24px;
}

.shop-switch input {
  width: 0;
  height: 0;
  opacity: 0;
}

.shop-slider {
  position: absolute;
  inset: 0;
  border-radius: 24px;
  background-color: var(--vp-c-gray-3);
  cursor: pointer;
  transition: .2s;
}

.shop-slider:before {
  position: absolute;
  bottom: 3px;
  left: 3px;
  width: 18px;
  height: 18px;
  border-radius: 50%;
  background-color: white;
  content: '';
  transition: .2s;
}

.shop-switch input:checked + .shop-slider {
  background-color: var(--vp-button-brand-bg);
}

.shop-switch input:checked + .shop-slider:before {
  transform: translateX(18px);
}

.shop-switch input:focus-visible + .shop-slider {
  outline: 2px solid var(--vp-c-brand-1);
  outline-offset: 2px;
}

.shop-switch input:disabled + .shop-slider {
  opacity: 0.5;
  cursor: not-allowed;
}

@media (max-width: 560px) {
  .shop-add-country {
    grid-template-columns: minmax(0, 1fr);
  }

  .shop-option {
    grid-template-columns: minmax(0, 1fr) 70px 60px 32px;
  }
}
</style>
