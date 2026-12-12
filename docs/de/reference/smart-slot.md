---
description: Referenz zum Doorman FFI, dem Steck-Gateway für den Smart Slot, mit Revisionen, Spezifikationen, GPIO-Belegung und Schaltplänen.
---

# Doorman FFI <Badge type="tip" text="Smart Slot" />
Doorman FFI ist ein kompaktes Steck-Gateway mit ESP32. Es wird direkt in den Smart Slot der Innenstation gesteckt und von ihr versorgt, eine Verkabelung an den Bus-Klemmen ist nicht nötig.

::: warning IN ENTWICKLUNG
Die Firmware des Doorman FFI deckt bisher das System ab: WLAN, Updates und die Smart-Home-Anbindung (Home Assistant, MQTT oder eigenständig), auf Wunsch mit Nuki Bridge. Die Bus- und Gegensprech-Funktionen sind noch in Arbeit. Du findest sie im [Web-Installer](../guide/firmware/installation) und im [Firmware Build-Service](../guide/firmware/build-service).
:::

## GPIO
| GPIO | Verwendungszweck |
| :----- | :----- |
| GPIO00 | Boot-Modus, als Testpunkt herausgeführt |
| GPIO04 | Bus TX, nur bei normalen TASTA Modellen |
| GPIO13 | Smart-Slot-Signal |
| GPIO14 | Smart-Slot-Signal |
| GPIO15 | Smart-Slot-Signal |
| GPIO25 | Bus RX, nur bei normalen TASTA Modellen |
| GPIO26 | Bus RX (verbunden mit GPIO25) |
| GPIO27 | RGB-Status-LED (WS2812B) |
| GPIO33 | Smart-Slot-Signal |
| RXD0 / TXD0 | Serielle Schnittstelle zum Flashen, als Testpunkte herausgeführt |

Der Smart Slot führt den Bus nur bei normalen TASTA Modellen. Bei TASTA Pro und SENSO Modellen liegt der Bus nicht am Slot an, `Bus RX` und `Bus TX` lassen sich dort also nicht nutzen.

## Schaltpläne
Die Hardware ist vollständig Open Source. Die KiCad-Dateien liegen im [GitHub-Repository](https://github.com/azoninc/doorman/tree/master/hardware/smart_slot). Lade die Seite neu, falls du Probleme mit den Viewern hast.

### Schaltplan-Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/smart_slot/doorman_smart_slot.kicad_sch" controls="full"></kicanvas-embed>

### PCB-Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/smart_slot/doorman_smart_slot.kicad_pcb" controls="full"></kicanvas-embed>

### Interactive BOM
Klicke [hier](../../smart_slot_ibom.html){target="_self"} um den interaktiven BOM-Viewer zu öffnen.

## Spezifikationen
| Eigenschaft | Wert |
| :----- | :----- |
| ESP32-Modul | ESP32-PICO-MINI-02 |
| Stromversorgung | 5 V aus der Innenstation über den Smart Slot, 3,3-V-Regler auf dem Board |
| Kompatible Innenstationen | TCS TASTA und SENSO Serie, Koch 60 und 70 Serie |
| Relais | Nicht vorhanden |
| Schraubklemmen | Nicht vorhanden |
| Audio Erweiterung | Nicht unterstützt |

Für alle anderen Innenstationen nimm das [Core Board](core-board).

## Revisionen
| Revision | Stand |
| :----- | :----- |
| 1.0.0 | Erste Version |

Alle Änderungen zwischen den Revisionen stehen im [Doorman FFI Changelog](/changelog/smart-slot).
