---
description: Doorman S3 Core Board Referenz, welche Sprechanlagen-Systeme und Hardware-Funktionen jede Revision unterstützt, Stromversorgung, Stromverbrauch und Relais-Spezifikationen.
---

# Core Board
Das Doorman S3 Core Board ist die Hauptplatine mit dem ESP32-S3, den Bus-Schaltungen, der Stromversorgung und dem Relais. Diese Seite zeigt, welche Sprechanlagen-Systeme und Hardware-Funktionen die einzelnen Revisionen des Doorman S3 Core Boards unterstützen. Die Firmware liest die Revision aus dem EFuse, du findest sie im Sensor `Hardware Revision` oder auf dem Aufdruck der Platine.

## Revisionen
| Revision | TC:BUS | SIEDLE:IN-HOME-BUS | SIEDLE:1+n / 6+n | SCS:BUS | Bus-Spannungssensor | Erweiterungs-Steckverbinder | `BUS PWR` Jumper |
| :----- | :-----: | :-----: | :-----: | :-----: | :-----: | :-----: | :-----: |
| 2.3.0 <Badge type="warning" text="Nächste" /> | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| 2.2.1 <Badge type="tip" text="Aktuell" /> | ✅ | ✅ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.2.0 | ✅ | ✅ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.1.0 <Badge type="danger" text="Fehlgeschlagen" /> | ✅ | ❌ | ❌ | ❌ | ✅ | ✅ | ✅ |
| 2.0.0 | ✅ | ⚠️ | ❌ | ❌ | ❌ | ✅ | ✅ |
| 1.6.x | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ✅ |
| 1.5.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ✅ |
| 1.4.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |
| 1.3.0 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |

✅ Unterstützt · ⚠️ Schaltung vorhanden, aber nicht stabil · ❌ Nicht verfügbar

- **TC:BUS** (TCS, Koch, umgelabelte Niko, Scantron und ältere Jung Modelle) funktioniert mit jeder Revision.
- **SIEDLE:IN-HOME-BUS** benötigt die überarbeiteten RX- und TX-Schaltungen der Revision 2.2.x. Revision 2.0.0 hat eine erste Version der Schaltung, die für einen zuverlässigen Betrieb nicht stabil genug ist.
- **SIEDLE:1+n**, **SIEDLE:6+n** und **SCS:BUS** (BTicino, Legrand, Tegui) benötigen Revision 2.3.0 oder neuer.
- **Bus-Spannungssensor** misst die aktuelle Busspannung an GPIO10, verfügbar ab Revision 2.1.0.
- **Erweiterungs-Steckverbinder** ist der 2x7-Pin Steckverbinder für Erweiterungsplatinen wie die [Audio Erweiterung](../guide/hardware/audio-extension), verfügbar ab Revision 2.0.0.
- **`BUS PWR` Jumper** versorgt den Doorman in 2-Draht-Installationen direkt aus dem TC:BUS, verfügbar ab Revision 1.5.0.

### Weitere Unterschiede
| Revision | ESP32 Modul | RGB-Status-LED | Extras an der Schraubklemme |
| :----- | :----- | :----- | :----- |
| 2.1.0 und neuer | ESP32-S3-MINI-1-N4R2 | SK6812 | GPIO40, `ET` (SIEDLE:1+n Etagenruf) |
| 2.0.0 | ESP32-S3-MINI-1-N4R2 | SK6812 | GPIO40, GPIO41 (externer Taster) |
| 1.6.x | ESP32-S3-WROOM-1-N8R8 | WS2812B | 3.3V, GPIO40, GPIO41 (externer Taster) |
| 1.3.0 - 1.5.0 | ESP32-S3-WROOM-1-N8R8 | WS2812B | GPIO41 (externer Taster, 10K Pull-up) |

Die vollständige Pinbelegung jeder Revision findest du in der [GPIO Pinbelegung](gpio), alle Änderungen zwischen den Revisionen im [Core Board Changelog](/changelog/core-board).

## Spezifikationen

### Stromversorgung
Dank des breiten Spektrums des Spannungswandlers kann der Doorman S3 mit einer Spannung von 5 bis 30V DC über die Schraubklemmen `P` und `b` oder über USB-C betrieben werden. Ab Revision 1.5.0 kann der `BUS PWR` Jumper die Platine in 2-Draht-Installationen direkt aus dem TC:BUS versorgen.

### Stromverbrauch
Die folgenden Tabellen zeigen den Stromverbrauch verschiedener Firmware-Varianten bei Betrieb mit einer **24 V DC-Spannungsversorgung**.

::: tip HINWEIS
Die integrierte RGB-Status-LED verbraucht zusätzlich etwa **4-7 mA**, sofern sie aktiv ist. Dieser Wert ist nicht in den unten aufgeführten Angaben enthalten.
:::

#### Standard Firmware
| Integration | Stromverbrauch |
| :----- | :-----: |
| Home Assistant | 15-20mA |
| MQTT | wird noch bestimmt |
| HomeKit | wird noch bestimmt |
| Custom | wird noch bestimmt |

#### Nuki-Bridge Firmware
| Integration | Stromverbrauch |
| :----- | :-----: |
| Home Assistant | 20-22mA |
| Custom | wird noch bestimmt |

### Relais
Beim Doorman S3 wird ein Solid-State-Relais verwendet. Dieses kann Lasten bis zu 40V bei maximal 2,5A schalten.
