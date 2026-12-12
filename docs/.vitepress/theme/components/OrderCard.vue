<script setup lang="ts">
// One order as the management sees it: customer, status, actions and the details.
// Used in the order list and for a looked up order on the order page.
import { computed, ref, watch } from 'vue'
import { VPButton } from 'vitepress/theme'
import dayjs from 'dayjs'
import { canResendMail, mailProblemText, orderStatus, previousStatus } from '../orderAdmin'

import MingcuteTimeFill from '~icons/mingcute/time-fill'
import IonMail from '~icons/ion/mail'
import IcBaselineDiscord from '~icons/ic/baseline-discord'
import PepiconsPopHash from '~icons/pepicons-pop/hash'
import PhCpuBold from '~icons/ph/cpu-bold'
import IconMdiUpdate from '~icons/mdi/update'
import IconMdiUndoVariant from '~icons/mdi/undo-variant'
import IconMdiChevronDown from '~icons/mdi/chevron-down'
import IconMdiPackageVariantClosed from '~icons/mdi/package-variant-closed'
import IconMdiNoteTextOutline from '~icons/mdi/note-text-outline'
import IconMdiEmailAlertOutline from '~icons/mdi/email-alert-outline'

const props = defineProps<{
  // The order with product_details, shipping_details, payment_details and country_details
  order: any
  // Names of the components by key, for the lines of the summary
  componentNames?: Record<string, string>
  processing?: boolean
  // Without own background, for use inside another card
  flat?: boolean
  // In a list: only the head is shown until the card is opened
  collapsible?: boolean
}>()

const emit = defineEmits<{
  next: []
  cancel: []
  delete: []
  // Take the last step back
  back: []
  // The note of the management was changed
  note: [text: string]
  // A mail to the customer was written
  mail: [subject: string, message: string]
  // The mark of a mail that did not arrive is taken away
  'dismiss-problem': []
  // The mail of the current status is sent once more
  resend: []
  // The mail address is corrected
  email: []
}>()

const state = computed(() => orderStatus(props.order.status))

// A collapsible card starts closed, its head says what was ordered
const open = ref(!props.collapsible)
const content = computed(() => props.order.amount + ' × ' + (props.order.product_details?.name || props.order.product))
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

// How long the order is in its status, and for an order that waits for payment how far the reminders are
const waiting = computed(() => {
  const order = props.order
  // Orders taken over from the old list have no dates
  const since = order.updated_timestamp || order.timestamp
  const days = Math.max(0, dayjs().diff(dayjs.unix(since), 'day'))
  const parts = [state.value.label + (!since ? '' : days === 0 ? ' since today' : ' for ' + days + (days === 1 ? ' day' : ' days'))]
  const payment = order.payment_state
  if (order.status === 'pending_payment' && payment) {
    if (payment.exempt) {
      parts.push('no reminders, not cancelled automatically')
    } else {
      parts.push(payment.reminders + ' of ' + payment.max_reminders + ' reminders sent')
      parts.push('cancelled on ' + dayjs.unix(payment.cancel_at).format('DD.MM.YYYY') + ' at the earliest')
    }
  }
  return parts.join(' · ')
})

const previous = computed(() => previousStatus(props.order.status))

// The note is edited here and stored when it is saved
const note = ref(props.order.note || '')
watch(() => [props.order.id, props.order.note], () => { note.value = props.order.note || ''; noteOpen.value = false })
// Without a note only a link to add one is shown, so the list stays short
const noteOpen = ref(false)
const noteChanged = computed(() => note.value.trim() !== (props.order.note || ''))

// A mail to the customer. The text starts with the greeting and ends with the name, as the
// customer reads it: nothing is added when it is sent.
const mailOpen = ref(false)
const mailSubject = ref('')
const mailText = ref('')
function startMail() {
  const name = String(props.order.fullname || '').trim().split(/\s+/)[0]
  const german = props.order.language === 'de'
  mailSubject.value = 'Doorman #' + props.order.hash
  mailText.value = 'Hey' + (name ? ' ' + name : '') + ',\n\n\n\n' + (german ? 'Beste Grüße' : 'Best regards') + '\nFlo'
  mailOpen.value = true
}
const mailReady = computed(() => mailSubject.value.trim() !== '' && mailText.value.trim() !== '')
// The form closes when the mail is on its way, a failed one stays to be sent again
watch(() => [props.order.id, props.order.messages?.length], () => { mailOpen.value = false })

const cancellable = computed(() => !['closed', 'cancelled', 'shipped'].includes(props.order.status))
</script>

<template>
  <div class="order-card" :class="{ flat, collapsible, closed: !open }">
    <div class="header">
      <!-- Inside another card the customer, number, contact and status are already shown there -->
      <div v-if="!flat" class="title" :role="collapsible ? 'button' : undefined" :tabindex="collapsible ? 0 : undefined" :aria-expanded="collapsible ? open : undefined" @click="collapsible && (open = !open)" @keydown.enter.self="collapsible && (open = !open)">
        <div class="name"><IconMdiChevronDown v-if="collapsible" class="chevron" /> ORDER FROM {{ firstName }} <Badge :type="state.color">{{ state.label }}</Badge><Badge v-if="order.mail_problem" type="danger" :title="mailProblemText(order.mail_problem)">Mail not delivered</Badge></div>
        <div v-if="!flat" class="meta">
          <span v-if="collapsible"><IconMdiPackageVariantClosed /> {{ content }}</span>
          <span><MingcuteTimeFill /> {{ order.timestamp ? dayjs.unix(order.timestamp).format('DD.MM.YYYY') : 'Date unknown' }}</span>
          <span v-if="order.email"><IonMail /> <a :href="'mailto:' + order.email" @click.stop>{{ order.email }}</a></span>
          <span v-if="order.discord"><IcBaselineDiscord /> {{ order.discord }}</span>
          <span v-if="order.model"><PhCpuBold /> {{ order.model }}</span>
          <span><PepiconsPopHash /> {{ order.hash }}</span>
          <span><IconMdiUpdate /> {{ waiting }}</span>
          <span v-if="collapsible && order.note" class="meta-note"><IconMdiNoteTextOutline /> {{ order.note }}</span>
        </div>
      </div>
      <div class="actions">
        <VPButton v-if="state.next" :disabled="processing" type="button" :text="state.next" @click="$emit('next')" />
        <VPButton v-if="cancellable" theme="alt" :disabled="processing" type="button" text="Cancel" @click="$emit('cancel')" />
        <VPButton v-if="order.status == 'cancelled'" theme="alt" :disabled="processing" type="button" text="Delete" @click="$emit('delete')" />
        <button v-if="previous" type="button" class="back" :disabled="processing" :title="'Take a step back to ' + orderStatus(previous).label" :aria-label="'Take a step back to ' + orderStatus(previous).label" @click="$emit('back')"><IconMdiUndoVariant /></button>
        <slot name="actions" />
      </div>
    </div>
    <div v-if="flat" class="waiting"><IconMdiUpdate /> {{ waiting }}</div>
    <div v-show="open" class="details">
      <div v-if="order.mail_problem" class="section full-row mail-problem">
        <IconMdiEmailAlertOutline class="problem-icon" />
        <div class="problem-text">
          <b>A mail to {{ order.mail_problem.email }} did not arrive</b>
          <span>{{ mailProblemText(order.mail_problem) }} The customer may know nothing about the state of this order.</span>
          <span class="problem-reason">{{ dayjs.unix(order.mail_problem.at).format('DD.MM.YYYY') }}<template v-if="order.mail_problem.subject"> · "{{ order.mail_problem.subject }}"</template> · {{ order.mail_problem.reason }}</span>
        </div>
        <div class="problem-actions">
          <VPButton size="medium" :disabled="processing" type="button" text="Correct address" @click="emit('email')" />
          <VPButton v-if="canResendMail(order)" size="medium" theme="alt" :disabled="processing" type="button" text="Send mail again" @click="emit('resend')" />
          <VPButton size="medium" theme="alt" :disabled="processing" type="button" text="Dismiss" @click="emit('dismiss-problem')" />
        </div>
      </div>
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
      <div v-if="order.messages?.length" class="section full-row">
        <b>Your mails to the customer</b>
        <div v-for="(message, idx) in order.messages" :key="idx" class="sent-mail">
          <span class="sent-head">{{ dayjs.unix(message.at).format('DD.MM.YYYY HH:mm') }} · {{ message.subject }}</span>
          <div class="lines notes">{{ message.message }}</div>
        </div>
      </div>
      <div v-if="mailOpen" class="section full-row own-note">
        <label :for="'mail-subject-' + order.id"><b>Mail to {{ order.email }}</b> <span>sent as written here, the customer wrote in {{ order.language === 'de' ? 'German' : 'English' }}</span></label>
        <input :id="'mail-subject-' + order.id" v-model="mailSubject" type="text" maxlength="200" placeholder="Subject" aria-label="Subject" />
        <textarea v-model="mailText" rows="6" maxlength="10000" aria-label="Text of the mail"></textarea>
        <div class="note-actions">
          <VPButton size="medium" :disabled="processing || !mailReady" type="button" text="Send mail" @click="emit('mail', mailSubject.trim(), mailText.trim())" />
          <VPButton size="medium" theme="alt" type="button" text="Discard" @click="mailOpen = false" />
        </div>
      </div>
      <div class="add-links">
        <button v-if="order.email && !mailOpen" type="button" class="add-note" @click="startMail">+ Write a mail</button>
        <button v-if="canResendMail(order)" type="button" class="add-note" :disabled="processing" @click="emit('resend')">Send last mail again</button>
        <button type="button" class="add-note" :disabled="processing" @click="emit('email')">{{ order.email ? 'Correct mail address' : 'Add mail address' }}</button>
        <button v-if="!order.note && !noteOpen" type="button" class="add-note" @click="noteOpen = true">+ Internal note</button>
      </div>
      <div v-if="order.note || noteOpen" class="section full-row own-note">
        <label :for="'note-' + order.id"><b>Internal note</b> <span>only you see it</span></label>
        <textarea :id="'note-' + order.id" v-model="note" rows="1" maxlength="2000" placeholder="e.g. asked for the model, waits for an answer"></textarea>
        <div v-if="noteChanged" class="note-actions">
          <VPButton size="medium" :disabled="processing" type="button" text="Save note" @click="emit('note', note.trim())" />
          <VPButton size="medium" theme="alt" type="button" text="Discard" @click="note = order.note || ''; noteOpen = false" />
        </div>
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

.collapsible .title {
  cursor: pointer;
}

.collapsible.closed .header {
  margin-bottom: 0;
}

.chevron {
  display: inline-block;
  vertical-align: -4px;
  font-size: 18px;
  transition: transform 0.25s;
}

.closed .chevron {
  transform: rotate(-90deg);
}

/* The note in the head of a closed card stays in one line */
.meta .meta-note {
  display: block;
  max-width: 100%;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.meta .meta-note svg {
  vertical-align: -2px;
}

.back {
  flex: none;
  display: flex;
  align-items: center;
  justify-content: center;
  width: 40px;
  height: 40px;
  border-radius: 20px;
  background-color: var(--vp-button-alt-bg);
  color: var(--vp-button-alt-text);
  font-size: 18px;
  transition: background-color 0.25s;
}

.back:hover:not(:disabled) {
  background-color: var(--vp-button-alt-hover-bg);
}

.back:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.waiting {
  display: flex;
  align-items: center;
  gap: 6px;
  margin-bottom: 12px;
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.own-note label {
  display: block;
  margin-bottom: 6px;
}

.add-links {
  flex: 1 1 100%;
  display: flex;
  flex-wrap: wrap;
  gap: 4px 20px;
}

.add-note {
  text-align: left;
  font-size: 13px;
  font-weight: 500;
  color: var(--vp-c-text-3);
  transition: color 0.25s;
}

.add-note:hover {
  color: var(--vp-c-brand-1);
}

.own-note label b {
  font-size: 14px;
  color: var(--vp-c-text-1);
}

.own-note label span {
  margin-left: 4px;
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.own-note input {
  display: block;
  width: 100%;
  margin: 0 0 8px;
  padding: 6px 10px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg);
  font-size: 14px;
  line-height: 22px;
}

.own-note input:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}

.section.mail-problem {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 10px 14px;
  background-color: var(--vp-custom-block-danger-bg);
}

.problem-icon {
  flex: none;
  font-size: 24px;
  color: var(--vp-c-danger-1);
}

.problem-text {
  flex: 1 1 260px;
  min-width: 0;
  display: flex;
  flex-direction: column;
  gap: 2px;
  font-size: 14px;
  line-height: 20px;
}

.problem-text b {
  color: var(--vp-c-text-1);
}

.problem-actions {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}

.problem-reason {
  font-size: 12px;
  line-height: 17px;
  color: var(--vp-c-text-3);
}

.name .VPBadge + .VPBadge {
  margin-left: 4px;
}

.sent-mail {
  margin-top: 8px;
}

.sent-mail + .sent-mail {
  padding-top: 8px;
  border-top: 1px solid var(--vp-c-divider);
}

.sent-head {
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.own-note textarea {
  display: block;
  width: 100%;
  min-height: 36px;
  margin: 0;
  padding: 6px 10px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg);
  font-size: 14px;
  line-height: 22px;
  font-family: inherit;
  resize: vertical;
  field-sizing: content;
}

.own-note textarea:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}

.note-actions {
  display: flex;
  gap: 8px;
  margin-top: 8px;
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

/* Flat: inside the request card of the order page. The details in boxes that stand out
   from the card, the actions below them as the end of the card. */
.flat .header {
  order: 2;
  margin: 20px 0 0;
}

.flat .actions {
  justify-content: flex-start;
}

.flat .section {
  flex-basis: 240px;
  padding: 14px 16px;
  background-color: var(--vp-c-bg);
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
