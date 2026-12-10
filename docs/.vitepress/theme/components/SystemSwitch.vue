<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, ref } from 'vue'
import { useData } from 'vitepress'
import { SYSTEMS, system, selectSystem } from '../system'

const { lang } = useData()
const label = computed(() => (lang.value.startsWith('de') ? 'Sprechanlagen-System' : 'Intercom System'))
const current = computed(() => SYSTEMS.find((s) => s.key === system.value) ?? SYSTEMS[0])

const open = ref(false)
const root = ref<HTMLElement | null>(null)

function choose(key: string) {
  selectSystem(key)
  open.value = false
}

function onDocumentClick(event: MouseEvent) {
  if (root.value && !root.value.contains(event.target as Node)) open.value = false
}

function onKeydown(event: KeyboardEvent) {
  if (event.key === 'Escape') open.value = false
}

onMounted(() => {
  document.addEventListener('click', onDocumentClick)
  document.addEventListener('keydown', onKeydown)
})

onBeforeUnmount(() => {
  document.removeEventListener('click', onDocumentClick)
  document.removeEventListener('keydown', onKeydown)
})
</script>

<template>
  <div ref="root" class="system-switch" :class="{ open }">
    <button type="button" class="system-switch-button" aria-haspopup="listbox" :aria-expanded="open" @click="open = !open">
      <span class="system-switch-text">
        <span class="system-switch-label">{{ label }}</span>
        <span class="system-switch-value">{{ current.short }}</span>
      </span>
      <span class="vpi-chevron-down system-switch-icon" />
    </button>
    <ul v-show="open" class="system-switch-menu" role="listbox">
      <li v-for="s in SYSTEMS" :key="s.key" role="option" :aria-selected="s.key === system" :class="{ active: s.key === system }" @click="choose(s.key)">
        <span class="system-switch-brand">{{ s.brand }}</span>
        <span class="system-switch-name">{{ s.short }}</span>
      </li>
    </ul>
  </div>
</template>

<style>
.system-switch {
  position: relative;
  margin: 12px 0 0;
  padding-bottom: 12px;
  border-bottom: 1px solid var(--vp-c-divider);
}

.system-switch-button {
  display: flex;
  align-items: center;
  justify-content: space-between;

  padding: 6px 10px;
  margin: 0 -10px;
  width: calc(100% + 20px);
  border-radius: 8px;
  text-align: left;
  transition: background-color 0.25s;
}

.system-switch-button:hover,
.system-switch.open .system-switch-button {
  background-color: var(--vp-c-default-soft);
}

.system-switch-text {
  display: flex;
  flex-direction: column;
  min-width: 0;
}

.system-switch-label,
.system-switch-brand {
  line-height: 16px;
  font-size: 11px;
  font-weight: 600;
  letter-spacing: 0.04em;
  text-transform: uppercase;
  color: var(--vp-c-text-3);
}

.system-switch-value,
.system-switch-name {
  line-height: 22px;
  font-size: 14px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.system-switch-icon {
  flex-shrink: 0;
  font-size: 14px;
  color: var(--vp-c-text-2);
  transition: transform 0.25s;
}

.system-switch.open .system-switch-icon {
  transform: rotate(180deg);
}

.system-switch-menu {
  position: absolute;
  top: calc(100% - 8px);
  left: -10px;
  right: -10px;
  z-index: 20;
  margin: 0;
  padding: 6px;
  list-style: none;
  border: 1px solid var(--vp-c-divider);
  border-radius: 12px;
  background-color: var(--vp-c-bg-elv);
  box-shadow: var(--vp-shadow-3);
}

.system-switch-menu li {
  display: flex;
  flex-direction: column;
  padding: 6px 10px;
  border-radius: 6px;
  cursor: pointer;
  transition: background-color 0.25s;
}

.system-switch-menu li:hover {
  background-color: var(--vp-c-default-soft);
}

.system-switch-menu li.active .system-switch-name {
  color: var(--vp-c-brand-1);
}
</style>
