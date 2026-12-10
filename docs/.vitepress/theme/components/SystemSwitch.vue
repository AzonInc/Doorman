<script setup lang="ts">
import { computed } from 'vue'
import { useData } from 'vitepress'
import { SYSTEMS, system, selectSystem } from '../system'

const { lang } = useData()
const label = computed(() => (lang.value.startsWith('de') ? 'Sprechanlagen-System' : 'Intercom System'))
</script>

<template>
  <div class="system-switch">
    <label class="system-switch-label" for="system-switch-select">{{ label }}</label>
    <div class="system-switch-field">
      <select id="system-switch-select" :value="system" @change="selectSystem(($event.target as HTMLSelectElement).value)">
        <option v-for="s in SYSTEMS" :key="s.key" :value="s.key">{{ s.name }} ({{ s.brand }})</option>
      </select>
    </div>
  </div>
</template>

<style>
.system-switch {
  margin: 16px 0 4px;
  padding: 10px 12px 12px;
  border-radius: 8px;
  background-color: var(--vp-c-bg-soft);
}

.system-switch-label {
  display: block;
  line-height: 20px;
  font-size: 12px;
  font-weight: 600;
  color: var(--vp-c-text-2);
}

.system-switch-field {
  position: relative;
  margin-top: 6px;
}

.system-switch-field::after {
  content: '';
  position: absolute;
  top: 50%;
  right: 10px;
  width: 6px;
  height: 6px;
  margin-top: -5px;
  border-right: 1.5px solid var(--vp-c-text-2);
  border-bottom: 1.5px solid var(--vp-c-text-2);
  transform: rotate(45deg);
  pointer-events: none;
}

.system-switch select {
  width: 100%;
  padding: 0 28px 0 10px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 6px;
  line-height: 32px;
  font-size: 13px;
  font-weight: 500;
  color: var(--vp-c-text-1);
  background-color: var(--vp-c-bg);
  appearance: none;
  cursor: pointer;
  transition: border-color 0.25s;
}

.system-switch select:hover,
.system-switch select:focus {
  border-color: var(--vp-c-brand-1);
  outline: none;
}
</style>
