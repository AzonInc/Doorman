---
description: Doorman FFI reference, the plug-in gateway for the Smart Slot, with revisions, specifications, GPIO assignment and schematics.
---

# Doorman FFI <Badge type="tip" text="Smart Slot" />
Doorman FFI is a compact plug-in gateway with an ESP32. It plugs directly into the Smart Slot of the indoor station and is powered by it, so no wiring to the bus terminals is needed.

::: warning IN DEVELOPMENT
Doorman FFI has a basic firmware so far: system, Wi-Fi, updates and the smart home connection (Home Assistant, MQTT or standalone), optionally with the Nuki Bridge. The bus and intercom functions are a work in progress. You find it in the [web installer](../guide/firmware/installation) and the [firmware build service](../guide/firmware/build-service).
:::

## GPIO
| GPIO | Purpose |
| :----- | :----- |
| GPIO00 | Boot mode, available as test point |
| GPIO04 | Bus TX, regular TASTA models only |
| GPIO13 | Smart Slot signal |
| GPIO14 | Smart Slot signal |
| GPIO15 | Smart Slot signal |
| GPIO25 | Bus RX, regular TASTA models only |
| GPIO26 | Bus RX (connected to GPIO25) |
| GPIO27 | Status LED (red). It shows the states the RGB LED of the Core Board shows with colours by how it blinks. |
| GPIO33 | Smart Slot signal |
| RXD0 / TXD0 | Serial interface for flashing, available as test points |

The Smart Slot only carries the bus on regular TASTA models. On TASTA Pro and SENSO models the bus is not connected to the slot, so `Bus RX` and `Bus TX` cannot be used there.

## Schematics
The hardware is fully open source. The KiCad source files are in the [GitHub repository](https://github.com/azoninc/doorman/tree/master/hardware/smart_slot). If you encounter any issues with the viewers, try refreshing the page.

### Schematics Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/smart_slot/doorman_smart_slot.kicad_sch" controls="full"></kicanvas-embed>

### PCB Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/smart_slot/doorman_smart_slot.kicad_pcb" controls="full"></kicanvas-embed>

### Interactive BOM
Click [here](../smart_slot_ibom.html){target="_self"} to open the interactive BOM viewer.

## Specifications
| Property | Value |
| :----- | :----- |
| ESP32 module | ESP32-PICO-MINI-02 |
| Power supply | 5 V from the indoor station through the Smart Slot, 3.3 V regulator on board |
| Compatible indoor stations | TCS TASTA and SENSO series, Koch 60 and 70 series |
| Relay | Not available |
| Screw terminals | Not available |
| Audio Extension | Not supported |

For all other indoor stations use the [Core Board](core-board).

## Revisions
| Revision | State |
| :----- | :----- |
| 1.0.0 | Initial release |

See the [Doorman FFI Changelog](../changelog/smart-slot) for all changes between the revisions.
