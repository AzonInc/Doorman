<script setup lang="ts">
// Dialog and canvas of the label printer. Opens by itself when labels are to be printed
// and the printer is not connected.
import { ref, watch } from 'vue'
import { VPButton } from 'vitepress/theme'
import { printerState, connectPrinter, disconnectPrinter, drawLabel, printCanvas, labelsFor, LABEL_WIDTH, LABEL_HEIGHT } from '../labelPrinter'

const emit = defineEmits<{
  error: [title: string, text: string]
}>()

const open = ref(false)
const preview = ref(false)
const canvas = ref<HTMLCanvasElement | null>(null)

watch(() => printerState.connected, connected => {
  if (connected) open.value = false
})

watch(() => printerState.error, error => {
  if (error) emit('error', 'Oops!', error)
})

async function connect(transport: 'ble' | 'serial') {
  try {
    await connectPrinter(transport)
  } catch (e: any) {
    console.log(e)
    emit('error', 'Connection Error!', e.message)
  }
}

// Prints the labels of an order. Answers false when the printer has to be connected first.
async function printLabels(order: any) {
  if (!printerState.connected || !canvas.value) {
    open.value = true
    return false
  }
  for (const type of labelsFor(order)) {
    await drawLabel(canvas.value, order, type)
    await printCanvas(canvas.value)
  }
  return true
}

async function testPrint() {
  try {
    await printCanvas(canvas.value!)
  } catch (e: any) {
    console.log(e)
    emit('error', 'Print Error!', e.message)
  }
}

defineExpose({ printLabels, show: () => { open.value = true } })
</script>

<template>
  <ContactModal :show="open" @close="open = false">
    <template #header>
      <h3>Label Printer</h3>
    </template>
    <template #body>
      <div class="printer-status">
        <span class="dot" :class="{ connecting: printerState.connecting, connected: printerState.connected }"></span>
        <div>
          <b v-if="printerState.connected">Connected</b>
          <b v-else-if="printerState.connecting">Connecting…</b>
          <b v-else>Not connected</b>
          <span v-if="printerState.connected">Labels are printed when you confirm a payment.</span>
          <span v-else-if="printerState.connecting">Choose the printer in the browser prompt.</span>
          <span v-else>Switch the printer on and connect it. It prints the labels when you confirm a payment.</span>
        </div>
      </div>
    </template>
    <template #footer>
      <template v-if="printerState.connected">
        <VPButton theme="alt" type="button" @click="preview = !preview; open = false" :text="preview ? 'Hide test print' : 'Test print'" />
        <VPButton theme="alt" type="button" @click="disconnectPrinter" text="Disconnect" />
        <VPButton type="button" @click="open = false" text="Done" />
      </template>
      <template v-else>
        <VPButton type="button" @click="connect('ble')" :disabled="printerState.connecting" text="Bluetooth" />
        <VPButton type="button" @click="connect('serial')" :disabled="printerState.connecting" text="USB" />
        <VPButton theme="alt" type="button" @click="open = false" text="Not now" />
      </template>
    </template>
  </ContactModal>

  <div v-show="preview" class="printer-preview">
    <b>Last label</b>
    <canvas ref="canvas" :width="LABEL_WIDTH" :height="LABEL_HEIGHT"></canvas>
    <div class="printer-preview-actions">
      <VPButton v-if="printerState.connected" type="button" @click="testPrint" text="Print" />
      <VPButton theme="alt" type="button" @click="preview = false" text="Close" />
    </div>
  </div>
</template>

<style scoped>
.printer-status {
  display: flex;
  align-items: flex-start;
  gap: 12px;
  width: 400px;
  max-width: 100%;
  padding: 14px 16px;
  border-radius: 12px;
  background-color: var(--vp-c-bg-soft);
}

.printer-status div {
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.printer-status b {
  line-height: 20px;
  color: var(--vp-c-text-1);
}

.printer-status div span {
  line-height: 20px;
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.printer-status .dot {
  flex-shrink: 0;
  width: 10px;
  height: 10px;
  margin-top: 5px;
  border-radius: 50%;
  background-color: var(--vp-c-danger-1);
}

.printer-status .dot.connecting {
  background-color: var(--vp-c-warning-1);
}

.printer-status .dot.connected {
  background-color: var(--vp-c-success-1);
}

.printer-preview {
  display: flex;
  flex-direction: column;
  align-items: flex-start;
  gap: 10px;
  margin: 20px 0;
}

.printer-preview canvas {
  max-width: 100%;
  border: 1px solid var(--vp-c-divider);
  border-radius: 8px;
}

.printer-preview-actions {
  display: flex;
  gap: 10px;
}
</style>
