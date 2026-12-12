<script setup lang="ts">
// Asks the management before something is done to an order: what happens, and a text to enter where one is needed.
// ask() answers false when the dialog is dismissed, otherwise the entered text.
import { nextTick, ref } from 'vue'
import { VPButton } from 'vitepress/theme'
import ContactModal from './ContactModal.vue'
import type { OrderQuestion } from '../orderAdmin'

const question = ref<OrderQuestion | null>(null)
const text = ref('')
const field = ref<HTMLInputElement | null>(null)
let answer: ((value: string | false) => void) | null = null

function ask(q: OrderQuestion): Promise<string | false> {
  // A question that is still open counts as dismissed
  answer?.(false)
  question.value = q
  text.value = q.input?.value || ''
  nextTick(() => field.value?.focus())
  return new Promise(resolve => { answer = resolve })
}

function finish(value: string | false) {
  question.value = null
  answer?.(value)
  answer = null
}

function confirm() {
  const value = text.value.trim()
  if (question.value?.input && !value) {
    field.value?.focus()
    return
  }
  finish(value)
}

defineExpose({ ask })
</script>

<template>
  <ContactModal :show="!!question" @close="finish(false)">
    <template #header>
      <h3>{{ question?.title }}</h3>
    </template>
    <template #body>
      <p class="order-dialog-text">{{ question?.text }}</p>
      <div v-if="question?.input" class="order-dialog-input">
        <label for="order-dialog-field">{{ question.input.label }}</label>
        <input id="order-dialog-field" ref="field" v-model="text" type="text" maxlength="254" :placeholder="question.input.placeholder" @keydown.enter.prevent="confirm" />
      </div>
    </template>
    <template #footer>
      <div class="order-dialog-actions" :class="{ danger: question?.danger }">
        <VPButton theme="alt" type="button" text="Not now" @click="finish(false)" />
        <VPButton type="button" :text="question?.confirm" :disabled="!!question?.input && !text.trim()" @click="confirm" />
      </div>
    </template>
  </ContactModal>
</template>

<style scoped>
.order-dialog-text {
  margin: 0;
  max-width: 460px;
  line-height: 24px;
  color: var(--vp-c-text-2);
}

.order-dialog-input {
  display: flex;
  flex-direction: column;
  gap: 6px;
  margin-top: 16px;
}

.order-dialog-input label {
  font-size: 14px;
  font-weight: 500;
}

.order-dialog-input input {
  margin: 0;
  padding: 8px 12px;
  width: 100%;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
  background-color: var(--vp-c-bg);
  font-size: 14px;
}

.order-dialog-input input:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}

.order-dialog-actions {
  display: flex;
  flex-wrap: wrap;
  justify-content: flex-end;
  gap: 10px;
}

.order-dialog-actions.danger :deep(.VPButton.brand) {
  border-color: var(--vp-c-danger-1);
  background-color: var(--vp-c-danger-3);
  color: var(--vp-c-white);
}
</style>
