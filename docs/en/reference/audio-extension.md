---
description: Doorman S3 audio extension board reference with revisions, specifications, GPIO assignment and schematics.
---

# Audio Extension
The audio extension board plugs onto the extension board connector of the Doorman S3 core board and adds two-way audio on the intercom bus. See the [Audio Extension guide](../guide/hardware/audio-extension) for the assembly.

::: warning IN DEVELOPMENT
The audio extension is not finished yet. See the revisions below for the state of each one.
:::

## GPIO
The extension uses these pins of the extension board connector. They are not available for other purposes while the board is plugged in.

| GPIO | Purpose |
| :----- | :----- |
| GPIO07 | I²S MCLK |
| GPIO13 | I²C CLK (shared I²C bus) |
| GPIO14 | I²C DAT (shared I²C bus) |
| GPIO15 | I²S data from the codec to the ESP32 |
| GPIO16 | I²S data from the ESP32 to the codec |
| GPIO17 | I²S BCLK |
| GPIO18 | I²S LRCLK |

## Schematics
The hardware is fully open source. The KiCad source files are in the [GitHub repository](https://github.com/azoninc/doorman/tree/master/hardware/extension_audio). If you encounter any issues with the viewers, try refreshing the page.

### Schematics Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/extension_audio/doorman_extension_audio.kicad_sch" controls="full"></kicanvas-embed>

### PCB Viewer

<kicanvas-embed src="https://raw.githubusercontent.com/azoninc/doorman/master/hardware/extension_audio/doorman_extension_audio.kicad_pcb" controls="full"></kicanvas-embed>

### Interactive BOM
Click [here](../extension_audio_ibom.html){target="_self"} to open the interactive BOM viewer.

## Specifications
| Property | Value |
| :----- | :----- |
| Audio codec | [ES8311](http://www.everest-semi.com/pdf/ES8311%20PB.pdf), mono, connected with I²S and I²C |
| IO expander | PI4IOE5V6408 (I²C address `0x43`), switches the bus audio circuit on and off, from revision 2.3.0 |
| Power supply | The audio circuit is powered from the bus, limited by a 6.2 V zener diode, from revision 2.3.0 |
| Speaker and handset | Optional 6-pin header J1 (not populated) for an 8 Ω speaker, an earpiece and an electret microphone, from revision 2.3.0 |
| Connection | 2x7-pin extension board connector |
| Required core board | Doorman S3 revision 2.x.x |

The firmware for the audio extension controls the IO expander with the `Bus Audio` switch. It turns the bus audio circuit on while something is played or the microphone records, and off again when both are idle, so the board only draws bus current while audio is running. The status LED of the board is lit while the circuit is on.

From revision 2.3.0 a speaker and a handset can be connected to the header J1:

| Pin | Signal |
| :----- | :----- |
| 1 | Speaker + |
| 2 | Speaker − |
| 3 | Earpiece + |
| 4 | Earpiece − |
| 5 | Microphone (electret, powered by the board) |
| 6 | GND |

The switches `Loudspeaker` and `Earpiece` turn on the two amplifiers. They play what the codec plays and, while `Bus Audio` is on, the audio of the bus. While one of them is on, playback no longer turns on `Bus Audio` by itself, so it stays on the speaker or the earpiece unless you turn on `Bus Audio` as well. The switch `Handset Microphone` powers the microphone preamplifier, the bus hears it while `Bus Audio` is on. `Loudspeaker` and `Handset Microphone` turn each other off, because the microphone would pick up the speaker.

Speaker and microphone share one I²S bus in full duplex mode, both at 48 kHz. The firmware sets up the microphone, but nothing uses it yet.

Two alternative packages are in the repository but not part of the released firmware: `audio-intercom.yaml` for two way audio and `audio-assist.yaml`, which uses the bus audio as microphone and speaker of the Home Assistant Assist pipeline (16 kHz, started with the `Assist` switch, no wake word).

## Revisions
| Revision | Audio Codec | State |
| :----- | :----- | :----- |
| 2.3.0 | ES8311 | Redesigned bus audio circuit, not verified yet |
| 2.2.0 | ES8311 | Op-amp output buffer adds noise without improving the output |
| 2.1.0 | ES8311 | Audio output is limited, only about 50% reach the bus |
| 2.0.0 | ES8311 | Audio output is limited, only about 50% reach the bus |
| 1.0.0 | ES8388 | Audio input and output do not work |

See the [Audio Extension Changelog](../changelog/extension-audio) for all changes between the revisions.
