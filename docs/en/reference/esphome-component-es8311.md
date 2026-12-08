---
description: Complete documentation for the extended ES8311 audio codec ESPHome component, including setup, configuration, entities and usage details.
---

# ES8311 Audio Codec Component <Badge type="tip" text="es8311" />
The ES8311 component drives the [ES8311](http://www.everest-semi.com/pdf/ES8311%20PB.pdf) low power mono audio codec. It is an extended copy of the [ESPHome es8311 component](https://esphome.io/components/audio_dac/es8311/) and replaces it as soon as it is loaded via `external_components`. Existing `audio_dac` configurations keep working unchanged.

Compared to the upstream component it adds:

- The ADC data selection (register 0x44) that provides the DAC playback as a sample-accurate echo cancellation reference, no raw I²C writes needed anymore.
- Analog PGA gain, ADC gain scale and ADC/DAC volume in dB, changeable at runtime.
- Automatic level control (ALC), ADC automute (noise gate) and DAC dynamic range control (DRC).
- I²S format and clock polarity options.
- `number` and `switch` entities for everything that makes sense to change while the device is running. Their values are restored from flash on boot.

Settings that require a re-initialisation of the codec (clock, format, bit depth, sample rate) stay YAML only.

## Configuration
The `es8311` platform of the `audio_dac` component offers the following configuration options:

| Option                | Description                                                                                                                      | Required | Default  |
|-----------------------|----------------------------------------------------------------------------------------------------------------------------------|----------|----------|
| `id`                  | Unique ID for the component.                                                                                                     | | |
| `i2c_id`              | ID of the I²C bus the codec is connected to.                                                                                     | | |
| `address`             | I²C address of the codec. `0x18` when the CE pin is low, `0x19` when it is high.                                                 | | `0x18` |
| `bits_per_sample`     | Word length of the I²S data. One of `16bit`, `24bit`, `32bit`.                                                                   | | `16bit` |
| `sample_rate`         | Sample rate in Hz. Must match the I²S configuration.                                                                             | | `16000` |
| `use_mclk`            | Use the dedicated MCLK pin as clock source. If `false` the bit clock is used instead.                                             | | `true` |
| `mclk_multiple`       | MCLK frequency as a multiple of the sample rate. Must match the `mclk_multiple` of the I²S component.                            | | `256` |
| `mclk_inverted`       | Invert the MCLK input.                                                                                                           | | `false` |
| `sclk_inverted`       | Invert the bit clock input.                                                                                                      | | `false` |
| `lrclk_inverted`      | Invert the word select (LRCLK) polarity.                                                                                         | | `false` |
| `i2s_format`          | Serial data format. One of `i2s`, `left_justified`, `dsp`.                                                                       | | `i2s` |
| `use_microphone`      | Use a PDM digital microphone instead of the analog microphone input.                                                             | | `false` |
| `pga_gain`            | Analog microphone pre-amplifier gain, `0DB` to `30DB` in 3 dB steps.                                                             | | `30DB` |
| `mic_gain`            | ADC digital gain scale, `0DB` to `42DB` in 6 dB steps.                                                                           | | `42DB` |
| `adc_volume`          | ADC digital volume, `-95.5dB` to `32dB` in 0.5 dB steps.                                                                         | | `4.5dB` |
| `dac_volume`          | Initial DAC digital volume, `-95.5dB` to `32dB` in 0.5 dB steps.                                                                 | | `0dB` |
| `adc_data_select`     | Which data the codec sends on the I²S input line, see [ADC Data Selection](#adc-data-selection).                                 | | `adc` |
| `adc_to_dac_loopback` | Route the ADC data directly into the DAC (register 0x44 bit 7). Test feature.                                                    | | `false` |
| `alc`                 | ADC automatic level control, see [Level Control](#level-control).                                                                | | |
| `adc_automute`        | ADC automute (noise gate), see [Level Control](#level-control).                                                                  | | |
| `dac_drc`             | DAC dynamic range control, see [Level Control](#level-control).                                                                  | | |
| `dac_ramp_rate`       | Volume ramp rate of the DAC, raw register value `0` to `15`.                                                                     | | `0` |

### ADC Data Selection
The ES8311 can replace the left channel of the I²S microphone data with the audio it is currently playing. The echo canceller then receives a reference signal that is aligned to the microphone samples.

| Value          | Left channel          | Right channel |
|----------------|-----------------------|---------------|
| `adc`          | Microphone            | Microphone    |
| `dac_left_adc` | DAC playback          | Microphone    |

Use `dac_left_adc` when an echo canceller expects the playback reference on the left channel of the microphone stream. The option also accepts the raw register value `0` to `7` for the other selections documented in the ES8311 datasheet.

### Level Control
`alc`, `adc_automute` and `dac_drc` are optional blocks below the `audio_dac` entry. If a block is omitted the codec keeps its defaults for that function. All level and window values are raw register values as described in the ES8311 datasheet.

```yaml
audio_dac:
  - platform: es8311
    # ...
    alc:
      enabled: true
      max_level: 8
      min_level: 4
    adc_automute:
      noise_gate: 8
    dac_drc:
      enabled: false
```

#### `alc` (ADC automatic level control, registers 0x18 and 0x19)
Keeps the microphone level between the two target levels.

| Option        | Description                                                           | Required | Default |
|---------------|-----------------------------------------------------------------------|----------|---------|
| `enabled`     | Turn the ALC on. Can be toggled at runtime with the `alc` switch.     | | `true` |
| `max_level`   | Upper target level, `0` to `15`.                                      | | `8` |
| `min_level`   | Lower target level, `0` to `15`.                                      | | `4` |
| `window_size` | Window size of the level detector, `0` to `15`.                       | | `6` |

#### `adc_automute` (ADC noise gate, registers 0x18, 0x1A and 0x1B)
Mutes or attenuates the microphone while the level stays below the noise gate threshold.

| Option        | Description                                                                      | Required | Default |
|---------------|----------------------------------------------------------------------------------|----------|---------|
| `enabled`     | Turn the automute on. Can be toggled at runtime with the `adc_automute` switch.  | | `true` |
| `noise_gate`  | Noise gate threshold, `0` to `15`.                                               | | `8` |
| `window_size` | Window size of the level detector, `0` to `15`.                                  | | `6` |
| `volume`      | Attenuation applied while muted, `0` to `7`.                                     | | `0` |

#### `dac_drc` (DAC dynamic range control, registers 0x34 and 0x35)
Compresses the playback level between the two target levels.

| Option        | Description                                                           | Required | Default |
|---------------|-----------------------------------------------------------------------|----------|---------|
| `enabled`     | Turn the DRC on. Can be toggled at runtime with the `dac_drc` switch. | | `true` |
| `max_level`   | Upper target level, `0` to `15`.                                      | | `8` |
| `min_level`   | Lower target level, `0` to `15`.                                      | | `4` |
| `window_size` | Window size of the level detector, `0` to `15`.                       | | `6` |

## Number Inputs
The `es8311` Number platform exposes the gains and volumes in dB. Values set through the entities are stored in flash and restored on boot, overriding the values from the `audio_dac` configuration.

| Option          | Description                                                                              | Required | Range / Step             |
|-----------------|------------------------------------------------------------------------------------------|----------|--------------------------|
| `es8311_id`     | ID of the related `es8311` instance.                                                     | ✅ | |
| `dac_volume`    | Speaker (DAC) volume.                                                                    | | `-95.5` to `32` dB, `0.5` |
| `adc_volume`    | Microphone (ADC) digital volume.                                                         | | `-95.5` to `32` dB, `0.5` |
| `pga_gain`      | Analog microphone pre-amplifier gain.                                                    | | `0` to `30` dB, `3` |
| `mic_gain`      | ADC digital gain scale.                                                                  | | `0` to `42` dB, `6` |

Each number accepts the usual number options such as `name`, `id` and `icon`, plus `min_value`, `max_value` and `step` to narrow the range shown in the UI.

## Switches
The `es8311` Switch platform turns the level controllers on and off. Without a `restore_mode` the state configured under `audio_dac` is used.

| Option         | Description                                               | Required |
|----------------|-----------------------------------------------------------|----------|
| `es8311_id`    | ID of the related `es8311` instance.                      | ✅ |
| `alc`          | ADC automatic level control.                              | |
| `adc_automute` | ADC automute (noise gate).                                | |
| `dac_drc`      | DAC dynamic range control.                                | |

## Automations
The ES8311 component supports the [`audio_dac` automations](https://esphome.io/components/audio_dac/#automations-audio_dac) of ESPHome.

## Lambda Calls
### Volumes and gains
All values are written to the codec immediately and are also reflected by the number entities.

```cpp
id(es8311_dac).set_volume_db(-12.0f);          // DAC volume in dB, -95.5 to +32 in 0.5 dB steps
float db = id(es8311_dac).volume_db();         // current DAC volume in dB
id(es8311_dac).set_adc_volume_db(0.0f);        // ADC volume in dB
id(es8311_dac).set_adc_volume(0.75f);          // ADC volume as fraction, like set_volume()
float adc = id(es8311_dac).adc_volume();       // current ADC volume as fraction
id(es8311_dac).set_pga_gain_db(18.0f);         // analog PGA gain, rounded to 3 dB steps
id(es8311_dac).set_pga_gain(esphome::es8311::ES8311_PGA_GAIN_18DB);
id(es8311_dac).set_mic_gain_db(24.0f);         // ADC gain scale, rounded to 6 dB steps
id(es8311_dac).set_mic_gain(esphome::es8311::ES8311_MIC_GAIN_24DB);
```

### Level control
```cpp
id(es8311_dac).set_alc_enabled(true);                    // keep the configured levels
id(es8311_dac).set_alc(true, 8, 4, 6);                   // enabled, max_level, min_level, window_size
id(es8311_dac).set_adc_automute_enabled(false);
id(es8311_dac).set_adc_automute(true, 8, 6, 0);          // enabled, noise_gate, window_size, volume
id(es8311_dac).set_dac_drc_enabled(true);
id(es8311_dac).set_dac_drc(true, 8, 4, 6);               // enabled, max_level, min_level, window_size
id(es8311_dac).set_dac_ramp_rate(2);
```

### Routing
These calls change what the codec puts on its two digital audio paths. They are normally set once in YAML (`adc_data_select`, `adc_to_dac_loopback`), because the rest of the audio pipeline has to match. The lambdas exist for experiments and diagnostics.

**ADC data selection** controls what the codec sends to the ESP32 on the I²S microphone line (register 0x44, bits 6 to 4). With `ES8311_ADC_DATA_SELECT_ADC` both stereo channels carry the microphone signal. With `ES8311_ADC_DATA_SELECT_DAC_LEFT_ADC` the left channel carries the audio the codec is currently playing and the right channel the microphone. An echo canceller can use this left channel as its reference signal. Switching to `ADC` while such a setup is active breaks the echo cancellation, because the reference channel then contains the microphone instead of the playback.

```cpp
// Left channel = playback (AEC reference), right channel = microphone
id(es8311_dac).set_adc_data_select(esphome::es8311::ES8311_ADC_DATA_SELECT_DAC_LEFT_ADC);
// Both channels = microphone
id(es8311_dac).set_adc_data_select(esphome::es8311::ES8311_ADC_DATA_SELECT_ADC);
// Any other selection from the datasheet as raw value 0 to 7
id(es8311_dac).set_adc_data_select(2);
```

**ADC to DAC loopback** (register 0x44, bit 7) feeds the microphone signal straight into the speaker inside the codec, without the ESP32 in between. It is a test feature: enabling it lets you check microphone, codec and speaker with a single call, but with a speaker next to the microphone it feeds back immediately. Keep it off in normal operation.

```cpp
id(es8311_dac).set_adc_to_dac_loopback(true);   // hear the microphone on the speaker
id(es8311_dac).set_adc_to_dac_loopback(false);  // normal operation
```

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ es8311 ]

audio_dac:
  - platform: es8311
    id: es8311_dac
    i2c_id: i2c_bus
    address: 0x19
    bits_per_sample: 16bit
    sample_rate: 48000
    pga_gain: 24DB
    mic_gain: 24DB
    adc_data_select: dac_left_adc
    alc:
      enabled: false
      max_level: 8
      min_level: 4

number:
  - platform: es8311
    es8311_id: es8311_dac
    dac_volume:
      name: "Speaker Volume"
      min_value: -60
      max_value: 0
      step: 1
    pga_gain:
      name: "Mic Analog Gain"
    mic_gain:
      name: "Mic Digital Gain"

switch:
  - platform: es8311
    es8311_id: es8311_dac
    alc:
      name: "Mic Auto Level"
```
