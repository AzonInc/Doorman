<script setup lang="ts">
import { computed } from 'vue'
import { useData, withBase } from 'vitepress'
import IconMicrophone from '~icons/fluent-emoji/studio-microphone'

defineProps<{
  // Also link to the background section on the audio extension page
  more?: boolean
}>()

const CAMPAIGN_URL = 'https://gofund.me/9fb01a16e'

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
    <div class="icon" aria-hidden="true"><IconMicrophone /></div>
    <div class="content">
      <p class="title">{{ t.title }}</p>
      <p class="text">
        {{ t.text }}
        <a v-if="more" class="more" :href="t.moreLink">{{ t.more }}</a>
      </p>
    </div>
    <a class="button no-icon" :href="CAMPAIGN_URL" target="_blank" rel="noopener">{{ t.donate }}</a>
  </aside>
</template>

<style scoped>
.audio-campaign {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: space-between;
  gap: 16px 24px;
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

.audio-campaign .content {
  flex: 1 1 260px;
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
</style>
