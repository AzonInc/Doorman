---
description: Testseite des Firmware Build-Service. Wähle deine Optionen und lass den Server deine Doorman Firmware bauen.
search: false
layout: orderpage
editLink: false
lastUpdated: false
---

<script setup>
import FirmwareBuilder from '../../../.vitepress/theme/components/FirmwareBuilder.vue'
</script>

# Firmware Build-Service <Badge type="warning" text="Test" />

Wähle System, Hardware und Funktionen, und der Server baut dir eine passende Firmware. Sobald sie fertig ist, kannst du sie direkt aus dem Browser installieren oder herunterladen. Dazu bekommst du die YAML-Konfiguration, mit der du dieselbe Firmware selbst bauen kannst.

::: warning
Diese Seite ist ein Test. Der Service kann offline sein, und Builds können fehlschlagen.
:::

<ClientOnly>
<FirmwareBuilder />
</ClientOnly>
