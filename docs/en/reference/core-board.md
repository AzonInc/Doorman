---
description: Doorman S3 core board reference, which intercom systems and hardware features each revision supports, power supply, power consumption and relay specifications.
---

# Core Board
The Doorman S3 core board is the main PCB with the ESP32-S3, the bus circuits, the power supply and the relay. This page shows which intercom systems and hardware features each revision of the Doorman S3 core board supports. The firmware reads the revision from the EFuse, you can check it with the `Hardware Revision` sensor or the label on the board.

## Revisions
| Revision | TC:BUS | SIEDLE:IN-HOME-BUS | SIEDLE:1+n / 6+n | SCS:BUS | Bus Voltage Sensor | Extension Board Connector | `BUS PWR` Jumper |
| :----- | :-----: | :-----: | :-----: | :-----: | :-----: | :-----: | :-----: |
| 2.3.0 <Badge type="warning" text="Next" /> | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| 2.2.1 <Badge type="tip" text="Current" /> | ✅ | ✅ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.2.0 | ✅ | ✅ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.1.0 <Badge type="danger" text="Fail" /> | ✅ | ❌ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.0.0 | ✅ | ⚠️ | ❌ | ❌ | ❌ | ✅ | ✅ |
| 1.6.x | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ✅ |
| 1.5.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ✅ |
| 1.4.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |
| 1.3.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |

✅ Supported · ⚠️ Circuit present but not stable · ❌ Not available

- **TC:BUS** (TCS, Koch, rebranded Niko, Scantron and older Jung models) works on every revision.
- **SIEDLE:IN-HOME-BUS** needs the redesigned RX and TX circuits of revision 2.2.x. Revision 2.0.0 has a first version of the circuit that is not stable enough for reliable use.
- **SIEDLE:1+n**, **SIEDLE:6+n** and **SCS:BUS** (BTicino, Legrand, Tegui) need revision 2.3.x or newer.
- **Bus Voltage Sensor** reads the current bus voltage on GPIO10, available from revision 2.1.0.
- **Extension Board Connector** is the 2x7-pin header for extension boards like the [Audio Extension](../guide/hardware/audio-extension), available from revision 2.0.0.
- **`BUS PWR` Jumper** powers the Doorman directly from the TC:BUS in 2-wire installations, available from revision 1.5.0.

### Other Differences
| Revision | ESP32 Module | RGB Status LED | Screw Terminal Extras |
| :----- | :----- | :----- | :----- |
| 2.1.0 and newer | ESP32-S3-MINI-1-N4R2 | SK6812 | GPIO40, `ET` (SIEDLE:1+n storey call) |
| 2.0.0 | ESP32-S3-MINI-1-N4R2 | SK6812 | GPIO40, GPIO41 (external button) |
| 1.6.x | ESP32-S3-WROOM-1-N8R8 | WS2812B | 3.3V, GPIO40, GPIO41 (external button) |
| 1.3.0 - 1.5.0 | ESP32-S3-WROOM-1-N8R8 | WS2812B | GPIO41 (external button, 10K pull-up) |

See the [GPIO Pinout](gpio) for the complete pin assignment of each revision and the [Core Board Changelog](../changelog/core-board) for all changes between the revisions.

## Specifications

### Power Supply
Thanks to the wide voltage converter, the Doorman S3 can operate with a supply voltage ranging from 5 to 30V DC via the `P` and `b` screw terminals or USB-C. Starting with revision 1.5.0, the `BUS PWR` jumper can power the board directly from the TC:BUS in 2-wire installations.

### Power Consumption
The following tables outline the power consumption of different firmware variants when operating with a **24 V DC-input**.

::: tip NOTE
The integrated RGB status LED draws approximately **4-7 mA** when active. This is in addition to the values shown below.
:::

#### Standard Firmware
| Integration | Power Consumption |
| :----- | :-----: |
| Home Assistant | 15-20mA |
| MQTT | TBD |
| HomeKit | TBD |
| Custom | TBD |

#### Nuki-Bridge Firmware
| Integration | Power Consumption |
| :----- | :-----: |
| Home Assistant | 20-22mA |
| Custom | TBD |

### Relay
The relay is a solid-state type, capable of switching loads up to 40V with a maximum current of 2.5A.
