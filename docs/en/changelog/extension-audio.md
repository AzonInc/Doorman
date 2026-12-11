---
description: Explore the complete history of PCB revisions, including new features, improvements, and changes in each update.
---

# Audio Extension Changelog
This page highlights the new features, improvements, and changes made in each revision.

<AudioCampaign more />

## 2.3.0 <Badge type="warning" text="Next" />
- Remove `TLV9002IDSGR` Op-Amp
- Redesign bus audio: `ES8311` output drives the bus current via a transistor stage (Q3, Q4), bus audio is received via a divider to `MIC1P` with a `BAT54S` clamp
- Add `PI4IOE5V6408` IO expander (I2C 0x43) to switch the bus audio circuit on and off, no bus current while off
- Power the audio circuit from the bus, limited by a 6.2V zener diode (D1)
- Add status LED (D3)
- Add optional speaker and handset connection (J1, not populated): two `LM4871` amplifiers for an 8 Ω speaker and an earpiece, and a microphone preamplifier that feeds the bus send stage
- Remove pin headers J1 to J3 and test points TP1 to TP4

## 2.2.0 <Badge type="danger" text="Fail" />
- Add `TLV9002IDSGR` Op-Amp to buffer the audio output

#### Note
C15 and C16 cause problems. The Op-Amp generates further noise but does not improve the overall throughput.

## 2.1.0 <Badge type="danger" text="Fail" />
- Silkscreen improvement
- Change C4, C12, C8 and C14 to 50V 1210
- Add C15 and C16 additionally to C8 and C14 to double the capacity

#### Note
Audio output is limited, only 50% reach the bus.

## 2.0.0
- Change Extension Connector pinout
- Use `ES8311` mono codec instead of `ES8388` codec
- Differential audio in- and outputs
- Remove VCC from extension connector
- Remove second channel in- and outputs

#### Note
Audio output is limited, only 50% reach the bus.

## 1.0.0 <Badge type="info" text="Initial release" /> <Badge type="danger" text="Fail" />
No changelog available

#### Note
Audio output and input does not work, reason unknown.
ES8388 is now discontinued by Everest Semiconductor.