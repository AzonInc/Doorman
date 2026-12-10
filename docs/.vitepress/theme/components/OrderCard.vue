<script setup lang="ts">
// One order as the management sees it: customer, status, actions and the details.
// Used in the order list and for a looked up order on the order page.
import { computed } from 'vue'
import { VPButton } from 'vitepress/theme'
import dayjs from 'dayjs'
import { orderStatus } from '../orderAdmin'

import MingcuteTimeFill from '~icons/mingcute/time-fill'
import IonMail from '~icons/ion/mail'
import IcBaselineDiscord from '~icons/ic/baseline-discord'
import PepiconsPopHash from '~icons/pepicons-pop/hash'
import PhCpuBold from '~icons/ph/cpu-bold'

const props = defineProps<{
  // The order with product_details, shipping_details, payment_details and country_details
  order: any
  // Names of the components by key, for the lines of the summary
  componentNames?: Record<string, string>
  processing?: boolean
  // Without own background, for use inside another card
  flat?: boolean
}>()

defineEmits<{
  next: []
  cancel: []
  delete: []
}>()

const state = computed(() => orderStatus(props.order.status))
const firstName = computed(() => String(props.order.fullname || '').split(' ')[0].toUpperCase())
const productPrice = computed(() => (props.order.product_details?.price || 0) * props.order.amount)
const shippingPrice = computed(() => props.order.shipping_details?.price || 0)

const lines = computed(() => {
  const order = props.order
  const components = order.product_details?.components

  if (!components) {
    return [{ key: order.product, name: order.product_details?.name || order.product, amount: order.amount }]
  }

  return Object.entries(components).map(([key, quantity]) => ({
    key,
    name: props.componentNames?.[key] || key,
    amount: (quantity as number) * order.amount,
  }))
})

const cancellable = computed(() => !['closed', 'cancelled', 'shipped'].includes(props.order.status))
</script>

<template>
  <div class="order-card" :class="{ flat }">
    <div class="header">
      <div class="title">
        <!-- Inside another card the number, date and status are already shown there -->
        <div v-if="flat" class="name">{{ order.fullname }}</div>
        <div v-else class="name">ORDER FROM {{ firstName }} <Badge :type="state.color">{{ state.label }}</Badge></div>
        <div v-if="flat" class="meta">
          <span v-if="order.email"><a :href="'mailto:' + order.email">{{ order.email }}</a></span>
          <span v-if="order.discord">Discord: {{ order.discord }}</span>
          <span v-if="order.model">{{ order.model }}</span>
        </div>
        <div v-else class="meta">
          <span><MingcuteTimeFill /> {{ dayjs.unix(order.timestamp).format('DD.MM.YYYY') }}</span>
          <span v-if="order.email"><IonMail /> <a :href="'mailto:' + order.email">{{ order.email }}</a></span>
          <span v-if="order.discord"><IcBaselineDiscord /> {{ order.discord }}</span>
          <span v-if="order.model"><PhCpuBold /> {{ order.model }}</span>
          <span><PepiconsPopHash /> {{ order.hash }}</span>
        </div>
      </div>
      <div class="actions">
        <VPButton v-if="state.next" :disabled="processing" type="button" :text="state.next" @click="$emit('next')" />
        <VPButton v-if="cancellable" theme="alt" :disabled="processing" type="button" text="Cancel" @click="$emit('cancel')" />
        <VPButton v-if="order.status == 'cancelled'" theme="alt" :disabled="processing" type="button" text="Delete" @click="$emit('delete')" />
        <slot name="actions" />
      </div>
    </div>
    <div class="details">
      <div class="section">
        <b>Summary</b>
        <div class="summary">
          <div v-for="(line, idx) in lines" :key="line.key" class="row">
            <span>{{ line.amount }} × {{ line.name }}</span>
            <span class="price" :class="{ dimmed: idx !== 0 }">{{ (idx === 0 ? productPrice : 0).toFixed(2) }} €</span>
          </div>
          <div class="row">
            <span>1 × {{ order.shipping_details?.name || order.shipping_method }} ({{ order.shipping_region }})</span>
            <span class="price">{{ shippingPrice.toFixed(2) }} €</span>
          </div>
          <div class="row total">
            <span><b>Total via {{ order.payment_details?.name || order.payment_option }}</b></span>
            <span class="price"><b>{{ (productPrice + shippingPrice).toFixed(2) }} €</b></span>
          </div>
          <div v-if="order.tracking" class="row">
            <span>Tracking</span>
            <span class="price">{{ order.tracking }}</span>
          </div>
        </div>
      </div>
      <div class="section">
        <b>Address in {{ order.country_details?.name || order.country }}</b>
        <div class="lines">
          <span>{{ order.name }}</span>
          <span v-if="order.address_extra">{{ order.address_extra }}</span>
          <span>{{ order.street }}</span>
          <span>{{ order.zip }} {{ order.city }}</span>
        </div>
      </div>
      <div v-if="order.message" class="section" :class="{ 'full-row': order.message.length > 100 }">
        <b>Notes</b>
        <div class="lines notes">{{ order.message }}</div>
      </div>
    </div>
  </div>
</template>

<style scoped>
.order-card {
  display: flex;
  flex-direction: column;
  padding: 15px;
  border-radius: 12px;
  background-color: var(--vp-c-bg-soft);
  color: var(--vp-c-text-2);
}

.order-card.flat {
  padding: 0;
  border-radius: 0;
  background-color: transparent;
}

.header {
  display: flex;
  gap: 15px;
  align-items: center;
  flex-wrap: wrap;
  margin-bottom: 15px;
}

.title {
  flex: 1 1 300px;
  display: flex;
  flex-direction: column;
  min-width: 0;
}

.title .VPBadge {
  font-size: 11px;
  padding: 0 5px;
  line-height: 17px;
}

.name {
  line-height: 24px;
  font-weight: 600;
  font-size: var(--vp-custom-block-font-size);
}

.meta {
  display: flex;
  gap: 0 7px;
  font-size: var(--vp-custom-block-font-size);
  color: var(--vp-c-text-3);
  flex-wrap: wrap;
  align-items: center;
  overflow-wrap: anywhere;
}

.meta span {
  display: flex;
  align-items: center;
  gap: 3px;
}

.meta span svg {
  display: inline;
  flex: none;
}

.meta a {
  font-weight: inherit;
  text-decoration: none;
  color: inherit;
}

.meta a:hover {
  color: var(--vp-c-brand-1);
}

.actions {
  display: flex;
  gap: 10px;
  flex: 0 1 auto;
  flex-wrap: wrap;
  justify-content: flex-end;
}

/* Buttons keep the width of their text, so nothing is cut off */
.actions :deep(.VPButton) {
  flex: 0 0 auto;
  white-space: nowrap;
  text-align: center;
  text-decoration: none;
}

@media (max-width: 640px) {
  .actions {
    flex: 1 1 100%;
    justify-content: flex-start;
  }

  .actions :deep(.VPButton) {
    flex: 1 1 auto;
  }
}

.details {
  display: flex;
  gap: 15px;
  flex-wrap: wrap;
}

.section {
  flex: 1 1 220px;
  min-width: 0;
  padding: 12px;
  border-radius: 10px;
  background-color: var(--vp-custom-block-info-bg);
  overflow-wrap: anywhere;
}

/* Flat: looks like the request card of the order page. Plain headings, no tinted boxes,
   the lines set off by a rule on the left. */
.flat .header {
  gap: 12px 20px;
  margin-bottom: 20px;
}

.flat .name {
  font-size: 16px;
  color: var(--vp-c-text-1);
}

.flat .meta {
  gap: 2px 20px;
  font-size: 13px;
}

.flat .details {
  gap: 20px 40px;
}

.flat .section {
  padding: 0;
  border-radius: 0;
  background-color: transparent;
}

.flat .lines,
.flat .summary {
  gap: 6px;
  margin-top: 8px;
  padding-left: 14px;
  border-left: 2px solid var(--vp-c-divider);
}

.flat .lines span,
.flat .row {
  line-height: 22px;
}

.flat .total {
  border-top-color: var(--vp-c-divider);
}

.section.full-row {
  flex: 1 1 100%;
}

.section > b {
  font-size: 14px;
  color: var(--vp-c-text-1);
}

.lines,
.summary {
  display: flex;
  flex-direction: column;
  gap: 2px;
  margin-top: 4px;
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.lines span,
.row {
  line-height: 17px;
}

.notes {
  line-height: 20px;
  white-space: pre-wrap;
}

.row {
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 12px;
}

.price {
  flex: none;
  min-width: 70px;
  text-align: right;
  font-weight: 500;
  color: var(--vp-c-text-1);
}

.price.dimmed {
  font-weight: 400;
  color: var(--vp-c-text-3);
}

.total {
  margin-top: 6px;
  padding-top: 6px;
  border-top: 1px solid var(--vp-c-gray-3);
}
</style>
