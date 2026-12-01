<script setup lang="ts">
import { computed } from 'vue'
import { useData, withBase } from 'vitepress'
import { CAMPAIGN_URL } from '../campaign'
import IconMicrophone from '~icons/fluent-emoji/studio-microphone'

defineProps<{
  // Also link to the background section on the audio extension page
  more?: boolean
}>()

const { lang } = useData()

const t = computed(() => lang.value.startsWith('de')
  ? {
      title: 'Gib Doorman eine Stimme',
      text: 'Hören, wer vor der Tür steht, und direkt antworten: Hilf mit, die Audio Erweiterung mit professioneller Unterstützung fertigzustellen.',
      donate: 'Auf GoFundMe unterstützen',
      more: 'Mehr erfahren',
      moreLink: withBase('/de/guide/hardware/audio-extension#campaign')
    }
  : {
      title: 'Give Doorman a voice',
      text: 'Hear who is at the door and answer right away: help finish the audio extension with professional support.',
      donate: 'Support on GoFundMe',
      more: 'Learn more',
      moreLink: withBase('/guide/hardware/audio-extension#campaign')
    })
</script>

<template>
  <aside class="audio-campaign" :aria-label="t.title">
    <div class="layout">
      <div class="icon" aria-hidden="true"><IconMicrophone /></div>
      <div class="content">
        <p class="title">{{ t.title }}</p>
        <p class="text">
          {{ t.text }}
          <a v-if="more" class="more" :href="t.moreLink">{{ t.more }}</a>
        </p>
      </div>
      <a class="button no-icon" :href="CAMPAIGN_URL" target="_blank" rel="noopener">{{ t.donate }}</a>
    </div>
  </aside>
</template>

<style scoped>
.audio-campaign {
  container-type: inline-size;
  margin: 24px 0;
  padding: 24px;
  border: 2px solid transparent;
  border-radius: 12px;
  /* Tinted surface on top, hero gradient showing through as the border */
  background:
    linear-gradient(100deg, rgba(189, 52, 254, 0.22), rgba(65, 209, 255, 0.16)) padding-box,
    linear-gradient(var(--vp-c-bg), var(--vp-c-bg)) padding-box,
    linear-gradient(100deg, #bd34fe, #41d1ff) border-box;
  box-shadow: 0 8px 32px rgba(189, 52, 254, 0.2);
}

.audio-campaign .layout {
  display: grid;
  grid-template-columns: auto 1fr auto;
  align-items: center;
  gap: 16px 24px;
}

.audio-campaign .icon {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  width: 48px;
  height: 48px;
  border-radius: 6px;
  font-size: 28px;
  background-color: var(--vp-c-default-soft);
}

.audio-campaign .title {
  margin: 0;
  line-height: 28px;
  font-size: 20px;
  font-weight: 700;
  color: var(--vp-c-text-1);
}

.audio-campaign .text {
  margin: 0;
  padding-top: 4px;
  line-height: 24px;
  font-size: 14px;
  font-weight: 500;
  color: var(--vp-c-text-2);
}

.audio-campaign .button {
  padding: 0 24px;
  border-radius: 24px;
  line-height: 48px;
  font-size: 15px;
  font-weight: 600;
  text-align: center;
  white-space: nowrap;
  text-decoration: none;
  color: #fff;
  background: linear-gradient(100deg, #a31fe6, #3d63dd);
  transition: filter 0.25s;
}

.audio-campaign .button:hover {
  color: #fff;
  filter: brightness(1.12);
}

.audio-campaign .more {
  white-space: nowrap;
  text-decoration: underline;
  text-underline-offset: 2px;
  color: var(--vp-c-brand-1);
}

.audio-campaign .more:hover {
  color: var(--vp-c-brand-2);
}

/* Button moves below the text, aligned with its left edge */
@container (max-width: 599px) {
  .audio-campaign .layout {
    grid-template-columns: auto 1fr;
  }

  .audio-campaign .icon {
    align-self: start;
  }

  .audio-campaign .button {
    grid-column: 2;
    justify-self: start;
  }
}

/* Too narrow next to the icon column */
@container (max-width: 359px) {
  .audio-campaign .layout {
    column-gap: 16px;
  }

  .audio-campaign .button {
    grid-column: 1 / -1;
    justify-self: stretch;
    padding: 0 8px;
  }
}
</style>
