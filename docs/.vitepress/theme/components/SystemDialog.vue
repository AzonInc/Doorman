<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, watch } from 'vue'
import { useData } from 'vitepress'
import { DEFAULT_SYSTEM, SYSTEMS, system, systemUnset, selectSystem } from '../system'

// Asks for the intercom system on the first visit of the documentation.
// The start page and the order pages are not system specific.
const EXCLUDED_PAGES = ['order.md', 'order-management.md']

const { frontmatter, lang, page } = useData()

const t = computed(() => lang.value.startsWith('de')
  ? {
      title: 'Welche Sprechanlage hast du?',
      text: 'Die Dokumentation zeigt dann nur, was zu deinem System passt.',
      hint: 'Du kannst das System jederzeit in der Seitenleiste ändern.',
      skip: 'Später wählen'
    }
  : {
      title: 'Which intercom do you have?',
      text: 'The documentation then only shows what applies to your system.',
      hint: 'You can change the system in the sidebar at any time.',
      skip: 'Choose later'
    })

const open = computed(() =>
  systemUnset.value &&
  !page.value.isNotFound &&
  frontmatter.value.layout !== 'home' &&
  !EXCLUDED_PAGES.includes(page.value.relativePath.replace(/^de\//, ''))
)

// Keeps the current system (the default) and does not ask again
function skip() {
  selectSystem(system.value || DEFAULT_SYSTEM)
}

function onKeydown(event: KeyboardEvent) {
  if (event.key === 'Escape' && open.value) skip()
}

// The page behind the dialog must not scroll
watch(open, (value) => {
  document.documentElement.classList.toggle('system-dialog-open', value)
})

onMounted(() => window.addEventListener('keydown', onKeydown))

onBeforeUnmount(() => {
  window.removeEventListener('keydown', onKeydown)
  document.documentElement.classList.remove('system-dialog-open')
})
</script>

<template>
  <Transition name="system-dialog">
    <div v-if="open" class="system-dialog-backdrop" @click.self="skip">
      <div class="system-dialog" role="dialog" aria-modal="true" aria-labelledby="system-dialog-title">
        <p id="system-dialog-title" class="system-dialog-title">{{ t.title }}</p>
        <p class="system-dialog-text">{{ t.text }}</p>
        <ul class="system-dialog-list">
          <li v-for="s in SYSTEMS" :key="s.key">
            <button type="button" class="system-dialog-option" @click="selectSystem(s.key)">
              <span class="system-dialog-brand">{{ s.brand }}</span>
              <span class="system-dialog-name">{{ s.short }}</span>
            </button>
          </li>
        </ul>
        <div class="system-dialog-footer">
          <span class="system-dialog-hint">{{ t.hint }}</span>
          <button type="button" class="system-dialog-skip" @click="skip">{{ t.skip }}</button>
        </div>
      </div>
    </div>
  </Transition>
</template>

<style>
html.system-dialog-open {
  overflow: hidden;
}

.system-dialog-backdrop {
  position: fixed;
  inset: 0;
  z-index: 100;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 16px;
  background-color: var(--vp-backdrop-bg-color);
}

.system-dialog {
  width: 100%;
  max-width: 520px;
  max-height: 100%;
  overflow-y: auto;
  padding: 24px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 16px;
  background-color: var(--vp-c-bg-elv);
  box-shadow: var(--vp-shadow-5);
}

.system-dialog-title {
  margin: 0;
  line-height: 28px;
  font-size: 20px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.system-dialog-text {
  margin: 4px 0 0;
  line-height: 22px;
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.system-dialog-list {
  display: grid;
  grid-template-columns: repeat(2, 1fr);
  gap: 10px;
  margin: 20px 0 0;
  padding: 0;
  list-style: none;
}

/* TC:BUS is the most common system and gets the full width */
.system-dialog-list li:first-child {
  grid-column: 1 / -1;
}

.system-dialog-option {
  display: flex;
  flex-direction: column;
  width: 100%;
  height: 100%;
  padding: 12px 14px;
  border: 1px solid var(--vp-c-divider);
  border-radius: 10px;
  background-color: var(--vp-c-bg-soft);
  text-align: left;
  transition: border-color 0.25s, background-color 0.25s;
}

.system-dialog-option:hover,
.system-dialog-option:focus-visible {
  border-color: var(--vp-c-brand-1);
  background-color: var(--vp-c-brand-soft);
}

.system-dialog-brand {
  line-height: 16px;
  font-size: 11px;
  font-weight: 600;
  letter-spacing: 0.04em;
  text-transform: uppercase;
  color: var(--vp-c-text-3);
}

.system-dialog-name {
  line-height: 24px;
  font-size: 16px;
  font-weight: 600;
  color: var(--vp-c-text-1);
}

.system-dialog-footer {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
  margin-top: 20px;
}

.system-dialog-hint {
  line-height: 18px;
  font-size: 12px;
  color: var(--vp-c-text-3);
}

.system-dialog-skip {
  flex-shrink: 0;
  line-height: 20px;
  font-size: 13px;
  font-weight: 500;
  color: var(--vp-c-text-2);
  transition: color 0.25s;
}

.system-dialog-skip:hover {
  color: var(--vp-c-text-1);
}

.system-dialog-enter-active,
.system-dialog-leave-active {
  transition: opacity 0.2s;
}

.system-dialog-enter-from,
.system-dialog-leave-to {
  opacity: 0;
}

@media (max-width: 480px) {
  .system-dialog-list {
    grid-template-columns: 1fr;
  }
}
</style>
