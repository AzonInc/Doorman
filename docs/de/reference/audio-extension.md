---
description: Referenz zum Doorman S3 Audio Erweiterungsboard mit Revisionen, Spezifikationen, GPIO-Belegung und Schaltplänen.
---

# Audio Erweiterung
Das Audio Erweiterungsboard wird auf den Steckverbinder für Erweiterungen des Doorman S3 Core Boards gesteckt und ergänzt Zwei-Wege-Audio über den Bus der Gegensprechanlage. Den Zusammenbau zeigt die [Anleitung zur Audio Erweiterung](../guide/hardware/audio-extension).

::: warning IN ENTWICKLUNG
Die Audio Erweiterung ist noch nicht fertig. Den Stand der einzelnen Revisionen findest du unten.
:::

## GPIO
Die Erweiterung nutzt diese Pins des Steckverbinders für Erweiterungen. Solange das Board gesteckt ist, stehen sie nicht für andere Zwecke zur Verfügung.

| GPIO | Verwendungszweck |
| :----- | :----- |
| GPIO07 | I²S MCLK |
| GPIO13 | I²C CLK (gemeinsamer I²C-Bus) |
| GPIO14 | I²C DAT (gemeinsamer I²C-Bus) |
| GPIO15 | I²S Daten vom Codec zum ESP32 |
| GPIO16 | I²S Daten vom ESP32 zum Codec |
| GPIO17 | I²S BCLK |
| GPIO18 | I²S LRCLK |

## Schaltpläne
Die Hardware ist vollständig Open Source. Die KiCad-Dateien liegen im [GitHub-Repository](https://github.com/azoninc/doorman/tree/master/hardware/extension_audio). Lade die Seite neu, falls du Probleme mit den Viewern hast.

### Schaltplan-Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/extension_audio/doorman_extension_audio.kicad_sch" controls="full"></kicanvas-embed>

### PCB-Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/extension_audio/doorman_extension_audio.kicad_pcb" controls="full"></kicanvas-embed>

### Interactive BOM
Klicke [hier](../../extension_audio_ibom.html){target="_self"} um den interaktiven BOM-Viewer zu öffnen.

## Spezifikationen
| Eigenschaft | Wert |
| :----- | :----- |
| Audio-Codec | [ES8311](http://www.everest-semi.com/pdf/ES8311%20PB.pdf), mono, angebunden über I²S und I²C |
| IO-Expander | PI4IOE5V6408 (I²C-Adresse `0x43`), schaltet die Bus-Audio-Schaltung ein und aus, ab Revision 2.3.0 |
| Stromversorgung | Die Audio-Schaltung wird aus dem Bus versorgt, begrenzt durch eine 6,2-V-Zenerdiode, ab Revision 2.3.0 |
| Anschluss | 2x7-poliger Steckverbinder für Erweiterungen |
| Benötigtes Core Board | Doorman S3 Revision 2.x.x |

Die Firmware für die Audio Erweiterung steuert den IO-Expander über den Schalter `Bus Audio`. Sie schaltet die Bus-Audio-Schaltung ein, solange etwas abgespielt wird oder das Mikrofon aufnimmt, und wieder aus, wenn beides ruht. Das Board zieht also nur Strom aus dem Bus, solange Audio läuft. Die Status-LED des Boards leuchtet, solange die Schaltung eingeschaltet ist.

Lautsprecher und Mikrofon teilen sich einen I²S Bus im Vollduplex-Betrieb, beide mit 48 kHz. Die Firmware richtet das Mikrofon ein, nutzt es aber noch nicht.

Zwei alternative Pakete liegen im Repository, sind aber nicht Teil der veröffentlichten Firmware: `audio-intercom.yaml` für Gegensprechen und `audio-assist.yaml`, das das Bus-Audio als Mikrofon und Lautsprecher der Assist-Pipeline von Home Assistant nutzt (16 kHz, Start über den Schalter `Assist`, kein Wake Word).

## Revisionen
| Revision | Audio-Codec | Stand |
| :----- | :----- | :----- |
| 2.3.0 | ES8311 | Überarbeitete Bus-Audio-Schaltung, noch nicht verifiziert |
| 2.2.0 | ES8311 | Der Op-Amp als Ausgangspuffer rauscht, ohne den Ausgang zu verbessern |
| 2.1.0 | ES8311 | Audio-Ausgang zu schwach, nur etwa 50% erreichen den Bus |
| 2.0.0 | ES8311 | Audio-Ausgang zu schwach, nur etwa 50% erreichen den Bus |
| 1.0.0 | ES8388 | Audio-Eingang und -Ausgang funktionieren nicht |

Alle Änderungen zwischen den Revisionen stehen im [Changelog der Audio Erweiterung](/changelog/extension-audio).
