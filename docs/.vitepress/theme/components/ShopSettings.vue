<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import axios from 'axios'
import { VPButton } from 'vitepress/theme'

// Shop settings of the order management: products, stock, shipping, payment and the announcement.
// Every card is saved on its own, so a mistake in one does not block the others.
const emit = defineEmits<{ (e: 'changed'): void }>()

const api = axios.create({ withCredentials: true, baseURL: 'https://order.doorman.azon.ai' })

interface Product { key: string, name: string, price: number, available: boolean, components: Record<string, number> }
interface ShippingOption { key: string, name: string, price: number, max_items: number, isNew?: boolean }
interface Country { key: string, name: string }
interface Region { key: string, options: ShippingOption[], countries: Country[] }
interface PaymentOption { key: string, name: string, enabled: boolean }
interface StockItem { key: string, name: string, stock: number, reserved: number, available_units: number, add: number | null, date: string }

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

const regionKey = ref('DE')
const region = computed(() => regions.value.find((r) => r.key === regionKey.value))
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
async function loadStock(keepInputs = false) {
  const { data } = await api.get('/products')
  const before = new Map(stock.value.map((item) => [item.key, item]))
  stock.value = (data.components || []).map((c: any) => ({
    key: c.key,
    name: c.name,
    stock: c.stock,
    reserved: c.reserved,
    available_units: c.available_units,
    add: keepInputs ? before.get(c.key)?.add ?? null : null,
    date: dateValue(c.available_timestamp ? new Date(c.available_timestamp * 1000) : new Date())
  }))
  for (const item of stock.value) saved['date:' + item.key] = item.date
  if (!keepInputs) {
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

function show(id: string, text: string, error = false) {
  Object.assign(message, { id, text, error })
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
    for (const product of products.value) saved['product:' + product.key] = productState(product)
    for (const r of regions.value) saved['region:' + r.key] = regionState(r)
    if (!regions.value.some((r) => r.key === regionKey.value)) regionKey.value = regions.value[0]?.key || ''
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

function saveProduct(product: Product) {
  const id = 'product:' + product.key
  return save(id, async () => {
    await api.put(`/admin/products/${product.key}`, { name: product.name, price: product.price, components: cleanComponents(product) })
    saved[id] = productState(product)
  }, 'Saved')
}

function toggleProduct(product: Product) {
  const available = !product.available
  return save('product:' + product.key, async () => {
    await api.post(`/product/${product.key}/toggle-available`, { available })
    product.available = available
  }, available ? 'Enabled' : 'Disabled')
}

function saveRegion(r: Region) {
  const id = 'region:' + r.key
  return save(id, async () => {
    const { data } = await api.put(`/admin/shipping-regions/${r.key}`, {
      options: r.options.map(({ key, name, price, max_items }) => ({ key, name, price, max_items })),
      countries: r.countries
    })
    r.options = data.options
    r.countries = data.countries
    saved[id] = regionState(r)
  }, 'Saved')
}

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
  if (!/^[A-Z]{2}$/.test(key) || !name) return show('region:' + r.key, 'A country needs a two letter code and a name.', true)
  if (regions.value.some((other) => other.countries.some((c) => c.key === key))) return show('region:' + r.key, `${key} is in a region already.`, true)
  r.countries.push({ key, name })
  r.countries.sort((a, b) => a.name.localeCompare(b.name))
  Object.assign(newCountry, { key: '', name: '' })
  show('', '')
}

function togglePayment(option: PaymentOption) {
  const enabled = !option.enabled
  return save('payment:' + option.key, async () => {
    await api.put(`/admin/payment-options/${option.key}`, { enabled })
    option.enabled = enabled
  }, enabled ? 'Enabled' : 'Disabled')
}

function addStock(item: StockItem) {
  const amount = Number(item.add)
  return save('stock:' + item.key, async () => {
    await api.post(`/product/${item.key}/increase`, { amount })
    item.add = null
    await loadStock(true)
  }, `Added ${amount}`)
}

function saveRestockDate(item: StockItem) {
  return save('stock:' + item.key, async () => {
    await api.post(`/product/${item.key}/availability`, { timestamp: Math.floor(new Date(item.date + 'T00:00:00').getTime() / 1000) })
    saved['date:' + item.key] = item.date
  }, 'Date saved')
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
      <div class="shop-card">
        <div class="shop-card-header">
          <div class="shop-title">
            <div class="shop-name">Stock</div>
            <div class="shop-meta"><span>Counted per component. Reserved units belong to open orders, the restock date is shown while a component is sold out.</span></div>
          </div>
        </div>
        <div class="shop-table shop-table-stock">
          <div class="shop-row shop-row-head">
            <span>Component</span><span>In stock</span><span>Reserved</span><span>Available</span><span>Add stock</span><span>Restock date</span>
          </div>
          <div v-for="item in stock" :key="item.key" class="shop-row">
            <div class="shop-cell shop-cell-title"><b>{{ item.name }}</b></div>
            <div class="shop-cell" data-label="In stock">{{ item.stock }}</div>
            <div class="shop-cell" data-label="Reserved">{{ item.reserved }}</div>
            <div class="shop-cell" data-label="Available"><Badge :type="item.available_units > 0 ? 'tip' : 'danger'" :text="String(item.available_units)" /></div>
            <form class="shop-cell shop-cell-wide" data-label="Add stock" @submit.prevent="addStock(item)">
              <div class="shop-inline">
                <input v-model.number="item.add" type="number" min="1" step="1" placeholder="0" :aria-label="'Units of ' + item.name + ' to add'">
                <VPButton text="Add" :disabled="!!saving || !(Number(item.add) > 0)" />
              </div>
            </form>
            <form class="shop-cell shop-cell-wide" data-label="Restock date" @submit.prevent="saveRestockDate(item)">
              <div class="shop-inline">
                <input v-model="item.date" type="date" :aria-label="'Restock date of ' + item.name">
                <VPButton theme="alt" text="Save" :disabled="!!saving || !item.date || !isDirty('date:' + item.key, item.date)" />
              </div>
            </form>
            <span v-if="message.id === 'stock:' + item.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
          </div>
        </div>
      </div>

      <div class="shop-card">
        <div class="shop-card-header">
          <div class="shop-title">
            <div class="shop-name">Products</div>
            <div class="shop-meta"><span>Name and price appear in the mails and on the order page. The numbers say how many of each component a product contains. Texts and pictures are part of the order page.</span></div>
          </div>
        </div>
        <div class="shop-table" :style="{ '--shop-columns': `minmax(180px, 1fr) 110px repeat(${baseComponents.length}, 84px) 64px 90px` }">
          <div class="shop-row shop-row-head">
            <span>Name</span><span>Price (€)</span>
            <span v-for="component in baseComponents" :key="component.key">{{ component.name }}</span>
            <span>Offered</span><span></span>
          </div>
          <div v-for="product in products" :key="product.key" class="shop-row">
            <div class="shop-cell shop-cell-title" data-label="Name">
              <input v-model="product.name" type="text" maxlength="100" :title="product.key" :aria-label="'Name of ' + product.key">
            </div>
            <div class="shop-cell" data-label="Price (€)">
              <input v-model.number="product.price" type="number" min="0" step="0.01" :aria-label="'Price of ' + product.name">
            </div>
            <div v-for="component in baseComponents" :key="component.key" class="shop-cell" :data-label="component.name">
              <input v-model.number="product.components[component.key]" type="number" min="0" max="100" placeholder="–" :class="{ unused: !(Number(product.components[component.key]) > 0) }" :aria-label="component.name + ' in ' + product.name">
            </div>
            <div class="shop-cell" data-label="Offered">
              <label class="shop-switch" :title="product.available ? 'Offered on the order page' : 'Not offered'">
                <input type="checkbox" :checked="product.available" :disabled="!!saving" @change="toggleProduct(product)">
                <span class="shop-slider"></span>
              </label>
            </div>
            <div class="shop-cell shop-cell-action">
              <VPButton type="button" text="Save" :disabled="!!saving || !isDirty('product:' + product.key, productState(product))" @click="saveProduct(product)" />
            </div>
            <span v-if="message.id === 'product:' + product.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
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
      <div class="shop-pills">
        <button v-for="r in regions" :key="r.key" type="button" :class="{ active: regionKey === r.key }" @click="regionKey = r.key">
          {{ REGION_NAMES[r.key] || r.key }}<i v-if="isDirty('region:' + r.key, regionState(r))" title="Not saved yet">•</i>
        </button>
      </div>
      <div v-if="region" class="shop-card">
        <div class="shop-card-header">
          <div class="shop-title">
            <div class="shop-name">{{ REGION_NAMES[region.key] || region.key }} <Badge v-if="isDirty('region:' + region.key, regionState(region))" type="warning" text="Not saved" /></div>
            <div class="shop-meta">
              <span>{{ region.options.length }} {{ region.options.length === 1 ? 'option' : 'options' }}</span>
              <span>{{ region.countries.length }} {{ region.countries.length === 1 ? 'country' : 'countries' }}</span>
            </div>
          </div>
          <div class="shop-actions">
            <span v-if="message.id === 'region:' + region.key" :class="['shop-message', { error: message.error }]">{{ message.text }}</span>
            <VPButton type="button" text="Save region" :disabled="!!saving || !isDirty('region:' + region.key, regionState(region))" @click="saveRegion(region)" />
          </div>
        </div>
        <div class="shop-details">
          <div class="shop-section shop-section-wide">
            <b>Shipping options</b>
            <div class="shop-options">
              <div class="shop-option shop-option-head">
                <span>Name</span><span>Price (€)</span><span title="0 = no limit">Max. items</span><span></span>
              </div>
              <div v-for="(option, index) in region.options" :key="index" class="shop-option">
                <input v-model="option.name" type="text" maxlength="100" placeholder="e.g. DHL Paket" aria-label="Name" @input="nameOption(option)">
                <input v-model.number="option.price" type="number" min="0" step="0.01" aria-label="Price">
                <input v-model.number="option.max_items" type="number" min="0" aria-label="Maximum items, 0 for no limit">
                <button type="button" class="shop-remove" title="Remove this option" :disabled="region.options.length <= 1" @click="region.options.splice(index, 1)">×</button>
              </div>
            </div>
            <div><VPButton theme="alt" type="button" text="Add option" @click="addOption(region)" /></div>
            <span class="shop-hint">Max. items limits how many items fit into this option, 0 means no limit. The names here are used in the order management, the order page has its own texts.</span>
          </div>
          <div class="shop-section shop-section-wide">
            <b>Countries</b>
            <div class="shop-chips">
              <span v-for="(country, index) in region.countries" :key="country.key" class="shop-chip">
                {{ country.name }} <small>{{ country.key }}</small>
                <button type="button" :title="'Remove ' + country.name" :disabled="region.countries.length <= 1" @click="region.countries.splice(index, 1)">×</button>
              </span>
            </div>
            <form class="shop-add-country" @submit.prevent="addCountry(region)">
              <input v-model="newCountry.key" type="text" maxlength="2" placeholder="Code" aria-label="Two letter country code">
              <input v-model="newCountry.name" type="text" maxlength="100" placeholder="Country name" aria-label="Country name">
              <VPButton theme="alt" text="Add country" />
            </form>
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
  </div>
</template>

<style scoped>
.shop-settings {
  container-type: inline-size;
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.shop-tabs,
.shop-pills {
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

.shop-pills button {
  padding: 4px 14px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 20px;
  font-size: 14px;
  color: var(--vp-c-text-2);
  transition: color .25s, border-color .25s;
}

.shop-pills button.active {
  border-color: var(--vp-c-brand-1);
  color: var(--vp-c-brand-1);
}

.shop-pills button i {
  margin-left: 4px;
  font-style: normal;
  color: var(--vp-c-warning-1);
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

.shop-card-header {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 15px;
}

.shop-title {
  display: flex;
  flex: 1 1 auto;
  flex-direction: column;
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
  font-size: var(--vp-custom-block-font-size);
  color: var(--vp-c-text-3);
}

.shop-actions {
  display: flex;
  align-items: center;
  gap: 12px;
}

.shop-details {
  display: flex;
  flex-wrap: wrap;
  gap: 15px;
}

.shop-section {
  display: flex;
  flex: 1 1 320px;
  flex-direction: column;
  gap: 10px;
  min-width: 0;
  padding: 12px;
  border-radius: 10px;
  background-color: var(--vp-custom-block-info-bg);
}

.shop-section-wide {
  flex-basis: 440px;
}

.shop-section > b {
  line-height: 14px;
  font-size: 14px;
  color: var(--vp-c-text-1);
}

/* Tables: one head line, one tinted line per entry. In a narrow container every entry becomes a small card with its own labels. */
.shop-table {
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.shop-cell {
  display: flex;
  flex-direction: column;
  gap: 4px;
  min-width: 0;
}

.shop-cell::before {
  display: none;
  line-height: 16px;
  font-size: 12px;
  color: var(--vp-c-text-3);
  content: attr(data-label);
}

.shop-cell b {
  color: var(--vp-c-text-1);
}

.shop-table-stock {
  --shop-columns: minmax(180px, 1fr) 80px 80px 80px 200px 260px;
}

.shop-row {
  display: grid;
  grid-template-columns: var(--shop-columns);
  align-items: center;
  gap: 6px 12px;
  padding: 8px 12px;
  border-radius: 10px;
  background-color: var(--vp-custom-block-info-bg);
  font-size: 14px;
}

.shop-row-head {
  align-items: end;
  padding-top: 0;
  padding-bottom: 2px;
  background-color: transparent;
  line-height: 16px;
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.shop-row > .shop-message {
  grid-column: 1 / -1;
}

.shop-row :deep(.VPBadge) {
  margin: 0;
  transform: none;
}

.shop-settings .shop-row input:not([type='checkbox']) {
  height: 40px;
  padding: 8px 10px;
}

.shop-settings .shop-row input.unused {
  color: var(--vp-c-text-3);
}

.shop-row :deep(.VPButton) {
  flex-shrink: 0;
}

.shop-inline {
  display: flex;
  gap: 8px;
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

@container (max-width: 1000px) {
  .shop-row-head {
    display: none;
  }

  .shop-row {
    grid-template-columns: repeat(auto-fill, minmax(96px, 1fr));
    align-items: start;
    gap: 12px;
    padding: 12px;
  }

  .shop-cell[data-label]::before {
    display: block;
  }

  .shop-cell-title,
  .shop-cell-action {
    grid-column: 1 / -1;
  }

  .shop-cell-wide {
    grid-column: span 2;
  }

  .shop-cell-action {
    align-items: flex-end;
  }
}

@container (max-width: 420px) {
  .shop-cell-wide {
    grid-column: 1 / -1;
  }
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
