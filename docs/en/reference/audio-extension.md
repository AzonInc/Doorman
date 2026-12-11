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

### How the switches work together
Four switches decide what is heard where. All of them are off after a restart.

| Switch | What it turns on |
| :----- | :----- |
| `Bus Audio` | The connection between the board and the intercom bus, in both directions |
| `Loudspeaker` | The amplifier for the speaker on pins 1 and 2 |
| `Earpiece` | The amplifier for the earpiece on pins 3 and 4 |
| `Handset Microphone` | The supply and the preamplifier for the microphone on pin 5 |

The board has these signal paths:

| From | To | Required switches |
| :----- | :----- | :----- |
| Playback of the media player | Bus (door station) | `Bus Audio` |
| Playback of the media player | Speaker | `Loudspeaker` |
| Playback of the media player | Earpiece | `Earpiece` |
| Bus (door station) | Speaker | `Bus Audio` and `Loudspeaker` |
| Bus (door station) | Earpiece | `Bus Audio` and `Earpiece` |
| Bus (door station) | Microphone input of the codec | `Bus Audio` |
| Handset microphone | Bus (door station) | `Bus Audio` and `Handset Microphone` |

The paths between the bus, the speaker, the earpiece and the handset microphone are analog. They work without the ESP32 playing or recording anything, the switches only have to be on.

This gives these typical cases:

| `Bus Audio` | `Loudspeaker` | `Earpiece` | `Handset Microphone` | Result |
| :----- | :----- | :----- | :----- | :----- |
| off | on | off | off | Playback is heard on the speaker only. Nothing reaches the bus. |
| off | off | on | off | Playback is heard in the earpiece only. Nothing reaches the bus. |
| on | off | off | off | Playback goes to the bus, the codec records the bus. This is what the firmware does by itself. |
| on | on | off | off | Listening in: the door station is heard on the speaker. Playback goes to the bus and the speaker. |
| on | off | on | on | Handset call: the door station is heard in the earpiece and hears the handset microphone. |
| off | any | any | on | The microphone is powered, but nobody hears it. |

- `Loudspeaker` and `Handset Microphone` turn each other off, because the microphone would pick up the speaker and howl. Hands-free talking through speaker and handset microphone is not possible.
- `Loudspeaker` and `Earpiece` can be on at the same time.
- The handset microphone has no path of its own to the codec. The ESP32 only records it through the bus, so only while `Bus Audio` is on.
- What the board sends to the bus comes back attenuated on the receive side. You therefore hear your own voice and the playback quietly in the earpiece or the speaker while `Bus Audio` is on.
- The firmware turns `Bus Audio` on when a playback starts, but only if `Loudspeaker` and `Earpiece` are both off. With one of them on, the playback stays local unless you turn on `Bus Audio` yourself.
- The firmware turns `Bus Audio` off when a playback ends and the microphone is not recording, also if you turned it on yourself. If a sound is played during a handset call, turn `Bus Audio` on again afterwards.

### What you can connect

| Connection | Suitable | Not suitable |
| :----- | :----- | :----- |
| Speaker (pins 1 and 2) | Small 8 Ω speaker rated for 0.5 W or more | 4 Ω speakers, active speakers, amplifier or line inputs |
| Earpiece (pins 3 and 4) | Dynamic receiver capsule of a telephone or intercom handset (about 32 Ω to 300 Ω), small headphone driver | Piezo capsules, headphones with a common ground for both sides |
| Microphone (pins 5 and 6) | Two-wire electret capsule, plus on pin 5, minus (case) on pin 6 | Dynamic microphones, three-wire electret or MEMS microphones, microphones with their own supply |

- Both amplifiers have bridge outputs. Neither wire of the speaker or the earpiece may touch GND or the other output, so connect each of them with its own two wires.
- A handset with four wires (two for the receiver, two for the microphone) fits directly. A handset with three wires, where receiver and microphone share one wire, does not work.
- The speaker amplifier runs from the 3.3 V supply of the core board, which is powered from the bus. It delivers a few hundred milliwatts at most, enough for a small speaker next to the device but not for a loud room speaker.
- The earpiece has a 270 Ω series resistor, so it stays at handset volume even with a low impedance capsule.
- The microphone gets its supply from the board through pin 5 (3.3 V through about 3.2 kΩ) while `Handset Microphone` is on.
- Keep the wires short. Use a shielded cable for the microphone if it is longer than about 20 cm.

There is no separate volume for the speaker, the earpiece and the bus. The volume of the media player applies to all of them.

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
