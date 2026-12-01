<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, ref } from 'vue'
import { useData, withBase } from 'vitepress'
import { CAMPAIGN_URL } from '../campaign'

const STORAGE_KEY = 'doorman-audio-campaign-dismissed'
const SHOW_AFTER_MS = 6000
const HIDE_FOR_MS = 30 * 24 * 60 * 60 * 1000

// Never interrupt ordering or flashing. The audio page already covers the campaign.
const EXCLUDED_PAGES = [
  'order.md',
  'order-management.md',
  'guide/firmware/installation.md',
  'guide/hardware/audio-extension.md'
]

const { lang, page } = useData()

const open = ref(false)
let timer: ReturnType<typeof setTimeout> | undefined

const excluded = computed(() =>
  EXCLUDED_PAGES.includes(page.value.relativePath.replace(/^de\//, ''))
)

const t = computed(() => lang.value.startsWith('de')
  ? {
      alt: 'Meme: Ein Vogel fragt „You want some… audio?“',
      title: 'Lust auf Audio?',
      text: 'Hilf mit, die Audio Erweiterung für Doorman fertigzustellen.',
      donate: 'Auf GoFundMe unterstützen',
      more: 'Mehr erfahren',
      close: 'Schließen',
      moreLink: withBase('/de/guide/hardware/audio-extension#campaign')
    }
  : {
      alt: 'Meme: a bird asks "You want some… audio?"',
      title: 'Want some audio?',
      text: 'Help finish the audio extension for Doorman.',
      donate: 'Support on GoFundMe',
      more: 'Learn more',
      close: 'Close',
      moreLink: withBase('/guide/hardware/audio-extension#campaign')
    })

// localStorage throws when the browser blocks site data
function recentlyDismissed() {
  try {
    return Date.now() - Number(localStorage.getItem(STORAGE_KEY)) < HIDE_FOR_MS
  } catch {
    return false
  }
}

function dismiss() {
  open.value = false
  try {
    localStorage.setItem(STORAGE_KEY, String(Date.now()))
  } catch {}
}

function onKeydown(event: KeyboardEvent) {
  if (event.key === 'Escape' && open.value && !excluded.value) dismiss()
}

onMounted(() => {
  if (recentlyDismissed()) return
  timer = setTimeout(() => { open.value = true }, SHOW_AFTER_MS)
  window.addEventListener('keydown', onKeydown)
})

onBeforeUnmount(() => {
  clearTimeout(timer)
  window.removeEventListener('keydown', onKeydown)
})
</script>

<template>
  <Transition name="campaign-popup">
    <div v-if="open && !excluded" class="campaign-popup" role="dialog" :aria-label="t.title">
      <button class="close" type="button" :aria-label="t.close" @click="dismiss">
        <svg viewBox="0 0 24 24" width="18" height="18" aria-hidden="true">
          <path d="M6 6l12 12M18 6L6 18" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" />
        </svg>
      </button>
      <img class="meme" :src="withBase('/audio-campaign-meme.png')" :alt="t.alt" width="490" height="436">
      <div class="body">
        <p class="title">{{ t.title }}</p>
        <p class="text">
          {{ t.text }}
          <a class="more" :href="t.moreLink" @click="dismiss">{{ t.more }}</a>
        </p>
        <a class="button" :href="CAMPAIGN_URL" target="_blank" rel="noopener" @click="dismiss">{{ t.donate }}</a>
      </div>
    </div>
  </Transition>
</template>

<style scoped>
.campaign-popup {
  position: fixed;
  right: 24px;
  bottom: 24px;
  /* Above the page and nav bar, below the mobile sidebar */
  z-index: 40;
  width: 320px;
  max-width: calc(100vw - 32px);
  max-height: calc(100vh - 48px);
  overflow: auto;
  border: 2px solid transparent;
  border-radius: 12px;
  background:
    linear-gradient(var(--vp-c-bg-elv), var(--vp-c-bg-elv)) padding-box,
    linear-gradient(100deg, #bd34fe, #41d1ff) border-box;
  box-shadow: 0 12px 40px rgba(0, 0, 0, 0.35);
}

.meme {
  display: block;
  width: 100%;
  height: auto;
}

.close {
  position: absolute;
  top: 8px;
  right: 8px;
  display: flex;
  align-items: center;
  justify-content: center;
  width: 36px;
  height: 36px;
  border-radius: 50%;
  color: #fff;
  background-color: rgba(0, 0, 0, 0.6);
  transition: background-color 0.25s;
}

.close:hover {
  background-color: rgba(0, 0, 0, 0.85);
}

.body {
  padding: 16px 20px 20px;
}

.title {
  line-height: 28px;
  font-size: 18px;
  font-weight: 700;
  color: var(--vp-c-text-1);
}

.text {
  padding: 2px 0 14px;
  line-height: 22px;
  font-size: 14px;
  color: var(--vp-c-text-2);
}

.more {
  white-space: nowrap;
  text-decoration: underline;
  text-underline-offset: 2px;
  color: var(--vp-c-brand-1);
}

.more:hover {
  color: var(--vp-c-brand-2);
}

.button {
  display: block;
  border-radius: 22px;
  line-height: 44px;
  font-size: 15px;
  font-weight: 600;
  text-align: center;
  color: #fff;
  background: linear-gradient(100deg, #a31fe6, #3d63dd);
  transition: filter 0.25s;
}

.button:hover {
  filter: brightness(1.12);
}

.campaign-popup-enter-active,
.campaign-popup-leave-active {
  transition: opacity 0.3s ease, transform 0.3s ease;
}

.campaign-popup-enter-from,
.campaign-popup-leave-to {
  opacity: 0;
  transform: translateY(24px);
}

@media (max-width: 639px) {
  .campaign-popup {
    right: 16px;
    bottom: 16px;
    width: 260px;
  }

  .body {
    padding: 12px 14px 14px;
  }

  .button {
    font-size: 14px;
  }
}

@media (prefers-reduced-motion: reduce) {
  .campaign-popup-enter-active,
  .campaign-popup-leave-active {
    transition: none;
  }
}

@media print {
  .campaign-popup {
    display: none;
  }
}
</style>
