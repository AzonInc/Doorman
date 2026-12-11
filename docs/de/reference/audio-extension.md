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
| Lautsprecher und Hörer | Optionale 6-polige Stiftleiste J1 (nicht bestückt) für einen 8-Ω-Lautsprecher, eine Hörkapsel und ein Elektretmikrofon, ab Revision 2.3.0 |
| Anschluss | 2x7-poliger Steckverbinder für Erweiterungen |
| Benötigtes Core Board | Doorman S3 Revision 2.x.x |

Die Firmware für die Audio Erweiterung steuert den IO-Expander über den Schalter `Bus Audio`. Sie schaltet die Bus-Audio-Schaltung ein, solange etwas abgespielt wird oder das Mikrofon aufnimmt, und wieder aus, wenn beides ruht. Das Board zieht also nur Strom aus dem Bus, solange Audio läuft. Die Status-LED des Boards leuchtet, solange die Schaltung eingeschaltet ist.

Ab Revision 2.3.0 lassen sich an der Stiftleiste J1 ein Lautsprecher und ein Hörer anschließen:

| Pin | Signal |
| :----- | :----- |
| 1 | Lautsprecher + |
| 2 | Lautsprecher − |
| 3 | Hörkapsel + |
| 4 | Hörkapsel − |
| 5 | Mikrofon (Elektret, vom Board versorgt) |
| 6 | GND |

### Wie die Schalter zusammenspielen
Vier Schalter bestimmen, was wo zu hören ist. Nach einem Neustart sind alle aus.

| Schalter | Was er einschaltet |
| :----- | :----- |
| `Bus Audio` | Die Verbindung zwischen Board und Bus der Sprechanlage, in beide Richtungen |
| `Loudspeaker` | Den Verstärker für den Lautsprecher an Pin 1 und 2 |
| `Earpiece` | Den Verstärker für den Hörer an Pin 3 und 4 |
| `Handset Microphone` | Die Speisung und den Vorverstärker für das Mikrofon an Pin 5 |

Das Board hat diese Signalwege:

| Von | Nach | Nötige Schalter |
| :----- | :----- | :----- |
| Wiedergabe des Media Players | Bus (Außenstation) | `Bus Audio` |
| Wiedergabe des Media Players | Lautsprecher | `Loudspeaker` |
| Wiedergabe des Media Players | Hörer | `Earpiece` |
| Bus (Außenstation) | Lautsprecher | `Bus Audio` und `Loudspeaker` |
| Bus (Außenstation) | Hörer | `Bus Audio` und `Earpiece` |
| Bus (Außenstation) | Mikrofoneingang des Codecs | `Bus Audio` |
| Hörer-Mikrofon | Bus (Außenstation) | `Bus Audio` und `Handset Microphone` |

Die Wege zwischen Bus, Lautsprecher, Hörer und Hörer-Mikrofon sind analog. Sie funktionieren, ohne dass der ESP32 etwas abspielt oder aufnimmt, es müssen nur die Schalter eingeschaltet sein.

Daraus ergeben sich diese typischen Fälle:

| `Bus Audio` | `Loudspeaker` | `Earpiece` | `Handset Microphone` | Ergebnis |
| :----- | :----- | :----- | :----- | :----- |
| aus | ein | aus | aus | Die Wiedergabe ist nur am Lautsprecher zu hören. Auf den Bus gelangt nichts. |
| aus | aus | ein | aus | Die Wiedergabe ist nur im Hörer zu hören. Auf den Bus gelangt nichts. |
| ein | aus | aus | aus | Die Wiedergabe geht auf den Bus, der Codec nimmt den Bus auf. Das macht die Firmware von selbst. |
| ein | ein | aus | aus | Mithören: Die Außenstation ist am Lautsprecher zu hören. Die Wiedergabe geht auf Bus und Lautsprecher. |
| ein | aus | ein | ein | Gespräch über den Hörer: Die Außenstation ist im Hörer zu hören und hört das Hörer-Mikrofon. |
| aus | beliebig | beliebig | ein | Das Mikrofon wird gespeist, aber niemand hört es. |

- `Loudspeaker` und `Handset Microphone` schalten sich gegenseitig aus, weil das Mikrofon den Lautsprecher aufnehmen und pfeifen würde. Freisprechen über Lautsprecher und Hörer-Mikrofon ist nicht möglich.
- `Loudspeaker` und `Earpiece` können gleichzeitig eingeschaltet sein.
- Das Hörer-Mikrofon hat keinen eigenen Weg zum Codec. Der ESP32 nimmt es nur über den Bus auf, also nur solange `Bus Audio` eingeschaltet ist.
- Was das Board auf den Bus sendet, kommt abgeschwächt auf der Empfangsseite zurück. Du hörst deshalb deine eigene Stimme und die Wiedergabe leise im Hörer oder Lautsprecher, solange `Bus Audio` eingeschaltet ist.
- Die Firmware schaltet `Bus Audio` ein, wenn eine Wiedergabe startet, aber nur wenn `Loudspeaker` und `Earpiece` beide aus sind. Ist einer von beiden eingeschaltet, bleibt die Wiedergabe lokal, außer du schaltest `Bus Audio` selbst ein.
- Die Firmware schaltet `Bus Audio` aus, wenn eine Wiedergabe endet und das Mikrofon nicht aufnimmt, auch wenn du es selbst eingeschaltet hast. Wird während eines Gesprächs über den Hörer ein Ton abgespielt, schalte `Bus Audio` danach wieder ein.

### Was sich anschließen lässt

| Anschluss | Geeignet | Nicht geeignet |
| :----- | :----- | :----- |
| Lautsprecher (Pin 1 und 2) | Kleiner 8-Ω-Lautsprecher, belastbar mit 0,5 W oder mehr | 4-Ω-Lautsprecher, Aktivboxen, Verstärker- oder Line-Eingänge |
| Hörer (Pin 3 und 4) | Dynamische Hörkapsel eines Telefon- oder Sprechanlagenhörers (etwa 32 Ω bis 300 Ω), kleiner Kopfhörertreiber | Piezo-Kapseln, Kopfhörer mit gemeinsamer Masse für beide Seiten |
| Mikrofon (Pin 5 und 6) | Zweidraht-Elektretkapsel, Plus an Pin 5, Minus (Gehäuse) an Pin 6 | Dynamische Mikrofone, dreidrahtige Elektret- oder MEMS-Mikrofone, Mikrofone mit eigener Versorgung |

- Beide Verstärker haben Brückenausgänge. Keine der beiden Leitungen von Lautsprecher oder Hörer darf GND oder den anderen Ausgang berühren. Schließe beide also jeweils mit zwei eigenen Leitungen an.
- Ein Hörer mit vier Adern (zwei für die Hörkapsel, zwei für das Mikrofon) passt direkt. Ein Hörer mit drei Adern, bei dem sich Hörkapsel und Mikrofon eine Ader teilen, funktioniert nicht.
- Der Lautsprecher-Verstärker läuft an den 3,3 V des Core Boards, das aus dem Bus versorgt wird. Er liefert höchstens einige hundert Milliwatt. Das reicht für einen kleinen Lautsprecher am Gerät, aber nicht für einen lauten Raumlautsprecher.
- Der Hörer hat einen Vorwiderstand von 270 Ω und bleibt dadurch auch mit einer niederohmigen Kapsel auf Hörerlautstärke.
- Das Mikrofon wird über Pin 5 vom Board versorgt (3,3 V über etwa 3,2 kΩ), solange `Handset Microphone` eingeschaltet ist.
- Halte die Leitungen kurz. Nimm für das Mikrofon ein geschirmtes Kabel, wenn es länger als etwa 20 cm ist.

Für Lautsprecher, Hörer und Bus gibt es keine getrennte Lautstärke. Die Lautstärke des Media Players gilt für alle.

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
