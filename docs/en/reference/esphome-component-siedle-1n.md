---
description: Complete documentation for the SIEDLE:1+n ESPHome component, which also supports Siedle 6+n, including setup, configuration, and usage details.
---

# SIEDLE:1+n / 6+n Component <Badge type="tip" text="siedle_1n" /> <Badge type="warning" text="Experimental" />
The SIEDLE:1+n Component for ESPHome detects door calls of Siedle intercom systems that use the 1+n technology, for example with the in-house telephones HTS 711 and HTS 811. It also supports the older [6+n technology](#siedle-6-n), for example HT 511 and HT 611.

1+n is not a bus and carries no data. The door station signals a door call with the voltage of the call wire (terminal 7 against terminal 1), and the storey call uses a separate wire (ERT terminal).

| Line state | Voltage | Meaning |
| :----- | :----- | :----- |
| `idle` | 17 to 19 V DC | Nothing happens. For 30 seconds after a call, and during a conversation, the telephone is active and the line is at 14 to 16 V. |
| `door_call` | 22 to 24 V DC | The bell button of the door station is pressed. |

The values are the test data of the Siedle service manual (SHB 2000) for the HT 711.

The component reads the line in one of two ways:

- **ADC** (`adc_id`): the line voltage is sampled with an ADC sensor and compared with two thresholds. Below `idle_voltage` the line is idle, above `call_voltage` a door call is signalled, in between the previous state is kept. The Doorman firmware uses the bus voltage measurement of the core board this way.
- **GPIO** (`pin`): a detection circuit turns the line voltage into a digital signal that is active during a door call.

In both cases the reading is debounced over several samples.

::: warning
The component is not yet verified on real hardware. The voltages differ between installations, depending on the power supply, the cable length and the number of telephones. The Siedle system manual gives an idle voltage of 18 V. If the `Line State` is wrong, check the `Bus Voltage` sensor while idle and while the bell button is pressed and adjust `idle_voltage` and `call_voltage`.
:::

::: tip DOOR RELEASE
The door is opened with the relay of Doorman. Connect the relay to the door release contact `c` / `Tö`, the `Entrance Door` lock of the Doorman firmware then closes that contact. The component itself only reads the call line.
:::

## Configuration
| Option             | Description                                                                              | Required | Default |
|--------------------|------------------------------------------------------------------------------------------|----------|---------|
| `id`               | Unique ID for the component.                                                             | ✅ | |
| `adc_id`           | ID of an `adc` sensor that measures the line voltage. Either this or `pin`.              | | |
| `voltage_multiplier` | Factor from the ADC voltage to the line voltage, like the `multiply` filter of the sensor. | | `1.0` |
| `voltage_offset`   | Offset added after the multiplier, like the `offset` filter of the sensor.               | | `0.0` |
| `idle_voltage`     | Line voltage below which the line is idle.                                               | | `19.5V` |
| `call_voltage`     | Line voltage above which a door call is signalled. Must be greater than `idle_voltage`.  | | `21.5V` |
| `pin`              | GPIO pin of a call line detection circuit. Active while the bell button is pressed. Either this or `adc_id`. | | |
| `debounce_samples` | Samples in a row that are needed for a state change.                                     | | `3` |
| `hold_time`        | For call signals that pulsate, like the AC call of [6+n](#siedle-6-n): the door call ends only after no call level was sampled for this time. `0ms` turns it off. | | `0ms` |
| `update_interval`  | Time between two samples.                                                                | | `10ms` |
| `on_door_call`     | Automation that runs when the line state changes from `idle` to `door_call`.             | | |

The ADC is sampled by the component itself at `update_interval`, independent of the `update_interval` of the sensor. The sensor's own filters are not applied, so pass the same conversion as `voltage_multiplier` and `voltage_offset`.

```yaml
sensor:
  - platform: adc
    id: bus_voltage
    pin: GPIO10
    attenuation: 12dB
    update_interval: 5s
    filters:
      - multiply: 11.0
      - offset: 2.63

siedle_1n:
  id: siedle_1n_id
  adc_id: bus_voltage
  voltage_multiplier: 11.0
  voltage_offset: 2.63
  idle_voltage: 19.5V
  call_voltage: 21.5V
  on_door_call:
    - logger.log: "Someone rings at the entrance"
```

With a detection circuit on a GPIO, use `pin` instead and `inverted: true` if your circuit is low during a door call:

```yaml
siedle_1n:
  id: siedle_1n_id
  pin: GPIO9
```

## Binary Sensors
The `siedle_1n` Binary Sensor platform turns on while a door call is signalled.

| Option         | Description                                                                                      | Required | Default |
|----------------|--------------------------------------------------------------------------------------------------|----------|---------|
| `siedle_1n_id` | ID of the `siedle_1n` component.                                                                 | | |
| `auto_off`     | Turns the sensor off after this time, even if the state is still present. `0s` follows the state. | | `0s` |

```yaml
binary_sensor:
  - platform: siedle_1n
    name: "Entrance Doorbell"
    auto_off: 0.2s
```

## Text Sensors
The `siedle_1n` Text Sensor platform publishes the line state: `idle` or `door_call`.

```yaml
text_sensor:
  - platform: siedle_1n
    name: "Line State"
```

## Siedle 6+n
The older 6+n technology is not a bus either, so the same component can read it. It differs from 1+n in the call signal:

| | 1+n | 6+n |
| :----- | :----- | :----- |
| Supply | 24 V DC | 8.3 V DC for speech (`+` / `9`), 12 V AC for call, door release and light (`b` / `c`) |
| Call wire | terminal 7 against terminal 1 | terminal 7 against `c` |
| Idle | 17 to 19 V DC | 0 V |
| Door call | 22 to 24 V DC | 12 V AC while the bell button is pressed |
| Storey call | `ERT` terminal | terminal 10 against `c`, 12 V AC from `b` while pressed |
| Door release | contact `c` / `Tö` | button between `6.1` (`I`) and `c`, 12 V AC |

In a 6+n system the call current flows from `b` of the power supply through the bell button of the door station to terminal 7 of the telephone, through its call device and back to `c`. Connect terminal 7 and `c` to the bus terminals `A` and `B` of Doorman, and the relay to `6.1` and `c` for the door release.

The line input of the Doorman core board has a bridge rectifier, so the AC call arrives as a positive voltage and the polarity of the two wires does not matter. Lower the thresholds, as the line is at 0 V while idle. If the rectified voltage is not smoothed it still pulsates at twice the mains frequency and the samples alternate between both levels. `hold_time` bridges these gaps, and an `update_interval` that is not a divisor of 10 ms keeps the samples from hitting the gaps for a long time. With a steady voltage both options are not needed, but they do no harm.

```yaml
siedle_1n:
  id: siedle_1n_id
  adc_id: bus_voltage
  voltage_multiplier: 11.0
  voltage_offset: 2.63
  idle_voltage: 3V
  call_voltage: 8V
  hold_time: 100ms
  update_interval: 3ms
```

The `SIEDLE:6+n` firmware of the [web installer](../guide/firmware/installation) uses the packages of the 1+n firmware with these values. They are the substitutions `siedle_idle_voltage`, `siedle_call_voltage`, `siedle_hold_time` and `siedle_update_interval`, which you can change in your own configuration.

### Storey call
The storey call of 6+n is 12 V AC on terminal 10. Behind the voltage divider of the `ET` input (100 kΩ / 10 kΩ) this is a positive half wave of about 1.5 V, which is too low for a digital input and pulsates. The `SIEDLE:6+n` firmware therefore reads the `ET` input with the ADC instead (`base/siedle-6n.yaml`): above 0.5 V the button is pressed, and the gaps between the half waves are bridged for 100 ms.

A diode at the `ET` input of the core board (D9, from revision 2.3.0) blocks the negative half wave. The storey call returns through `c`, which is already connected to a bus terminal for the door call.

::: warning
6+n is untested. The terminals and voltages above are taken from the Siedle service manual (SHB 2000), the thresholds are estimates. Measure terminal 7 against `c` with a multimeter first, and check the `Bus Voltage` sensor while the bell button is pressed. Doorman cannot be powered from a 6+n call wire, use USB-C.
:::

## Doorman Firmware
The `SIEDLE:1+n` and `SIEDLE:6+n` firmware need the Doorman S3 core board revision 2.3.x or newer. The `SIEDLE:1+n` firmware uses the component like this:

- **Entrance Doorbell**: detected with the bus voltage measurement of the core board. Connect terminal 7 and terminal 1 to the bus terminals `A` and `B` of Doorman. The thresholds are 19.5 V (idle) and 21.5 V (door call).
- **Apartment Doorbell**: the storey call, connect the ERT terminal to `ET` (0 V idle, around 24 V while pressed).
- **Entrance Door**: a lock that closes the door release contact `c` / `Tö` with the relay.
- **Door Release Duration**: how long the relay stays closed, 3 seconds by default.

Doorbell pattern events and Ring To Open work like with the bus systems. There is only one entrance door.
