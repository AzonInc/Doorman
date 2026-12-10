<script setup lang="ts">
import { useData } from 'vitepress'
import DefaultTheme from 'vitepress/theme'
import { nextTick, onMounted, provide } from 'vue'
import AudioCampaign from './components/AudioCampaign.vue'
import AudioCampaignPopup from './components/AudioCampaignPopup.vue'
import SystemDialog from './components/SystemDialog.vue'
import SystemSwitch from './components/SystemSwitch.vue'
import { restoreSystem } from './system'

const { isDark } = useData()

// Intercom system the documentation is shown for
onMounted(restoreSystem)

const enableTransitions = () =>
  'startViewTransition' in document &&
  window.matchMedia('(prefers-reduced-motion: no-preference)').matches

provide('toggle-appearance', async ({ clientX: x, clientY: y }: MouseEvent) => {
  if (!enableTransitions()) {
    isDark.value = !isDark.value
    return
  }

  const clipPath = [
    `circle(0px at ${x}px ${y}px)`,
    `circle(${Math.hypot(
      Math.max(x, innerWidth - x),
      Math.max(y, innerHeight - y)
    )}px at ${x}px ${y}px)`
  ]

  await document.startViewTransition(async () => {
    isDark.value = !isDark.value
    await nextTick()
  }).ready

  document.documentElement.animate(
    { clipPath: isDark.value ? clipPath.reverse() : clipPath },
    {
      duration: 300,
      easing: 'ease-in',
      pseudoElement: `::view-transition-${isDark.value ? 'old' : 'new'}(root)`
    }
  )
})
</script>

<template>
  <DefaultTheme.Layout>
    <template #home-features-before>
      <div class="home-campaign">
        <AudioCampaign class="home-campaign-card" more />
      </div>
    </template>
    <template #sidebar-nav-before>
      <SystemSwitch />
    </template>
    <template #layout-bottom>
      <AudioCampaignPopup />
      <SystemDialog />
    </template>
  </DefaultTheme.Layout>
</template>

<style>
/* Same gutters as the feature cards below */
.home-campaign {
  padding: 0 24px 16px;
}

.home-campaign .home-campaign-card {
  max-width: 1152px;
  margin: 0 auto;
}

@media (min-width: 640px) {
  .home-campaign {
    padding: 0 48px 16px;
  }
}

@media (min-width: 960px) {
  .home-campaign {
    padding: 0 64px 16px;
  }
}

::view-transition-old(root),
::view-transition-new(root) {
  animation: none;
  mix-blend-mode: normal;
}

::view-transition-old(root),
.dark::view-transition-new(root) {
  z-index: 1;
}

::view-transition-new(root),
.dark::view-transition-old(root) {
  z-index: 9999;
}

.VPSwitchAppearance {
  width: 22px !important;
}

.VPSwitchAppearance .check {
  transform: none !important;
}
</style>