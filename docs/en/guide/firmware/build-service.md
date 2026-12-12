---
description: Test page of the firmware build service. Pick your options and let the server build your Doorman firmware.
search: false
layout: orderpage
editLink: false
lastUpdated: false
---

<script setup>
import FirmwareBuilder from '../../../.vitepress/theme/components/FirmwareBuilder.vue'
</script>

# Firmware Build Service <Badge type="warning" text="Test" />

Pick your system, hardware and features, and the server builds a matching firmware for you. When it is ready you can install it straight from the browser or download it. You also get the YAML configuration to build the same firmware yourself.

::: warning
This page is a test. The service may be offline, and builds can fail.
:::

<ClientOnly>
<FirmwareBuilder />
</ClientOnly>
