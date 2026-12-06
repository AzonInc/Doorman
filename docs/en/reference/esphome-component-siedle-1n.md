---
description: Complete documentation for the SIEDLE:1+n ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:1+n Component <Badge type="tip" text="siedle_1n" /> <Badge type="warning" text="Experimental" />
The SIEDLE:1+n Component for ESPHome detects door calls of Siedle intercom systems that use the 1+n technology, for example with the in-house telephones HTS 711 and HTS 811.

Unlike [TC:BUS](./esphome-component), [SCS:BUS](./esphome-component-scs-bus) and [SIEDLE:IN-HOME-BUS](./esphome-component-siedle-in-home-bus), the 1+n system has no telegrams. The door station signals with the voltage between terminal 7 (call wire) and terminal 1. The Siedle system manual gives these values:

| Line state | Voltage | Meaning |
| :----- | :----- | :----- |
| `idle` | 18 V DC | Nothing happens. |
| `door_call` | rises to 24 V DC | The bell button of the door station is pressed. |
| `call_active` | around 15 V DC | After the door call, until the system returns to idle. |
| `not_connected` | below `min_voltage` | The line is not connected. |

The component samples the line voltage with an ADC sensor and derives the line state from two thresholds.

::: warning
The component is not yet verified on real hardware. The voltages differ between installations, depending on the power supply, the cable length and the number of telephones. Watch the voltage while idle and while someone rings, and adjust `call_voltage` and `busy_voltage` if needed.
:::

::: warning DOOR RELEASE
The component only reads the line. It does not send a door release, as it is not known how the in-house telephone signals it on the line. The Doorman firmware opens the door with the relay instead: wire the relay in parallel to the door release button of your in-house telephone.
:::

## Configuration
| Option               | Description                                                                               | Required | Default |
|----------------------|-------------------------------------------------------------------------------------------|----------|---------|
| `id`                 | Unique ID for the component.                                                              | ✅ | |
| `sensor`             | ID of the [ADC sensor](https://esphome.io/components/sensor/adc/) that measures the line.  | ✅ | |
| `voltage_multiplier` | The ADC voltage is multiplied by this value. Use the factor of the voltage divider.       | | `1.0` |
| `voltage_offset`     | Added after the multiplication.                                                           | | `0.0` |
| `call_voltage`       | At or above this voltage the line state is `door_call`.                                   | | `21.5V` |
| `busy_voltage`       | At or below this voltage the line state is `call_active`.                                 | | `16.5V` |
| `min_voltage`        | Below this voltage the line state is `not_connected`.                                     | | `5V` |
| `debounce_samples`   | Samples in a row that are needed for a state change.                                      | | `2` |
| `update_interval`    | Time between two samples.                                                                 | | `50ms` |
| `on_door_call`       | Automation that runs when the line state changes to `door_call`.                          | | |
| `on_call_end`        | Automation that runs when the line returns to `idle` after a call.                        | | |

The voltages must be in the order `min_voltage` < `busy_voltage` < `call_voltage`.

The ADC sensor is sampled directly, its filters and its update interval are not used. That is why the component has its own `voltage_multiplier` and `voltage_offset`.

```yaml
sensor:
  - platform: adc
    id: doorman_bus_voltage
    pin: GPIO10
    attenuation: 12dB

siedle_1n:
  id: siedle_1n_id
  sensor: doorman_bus_voltage
  voltage_multiplier: 11.0
  voltage_offset: 2.63
  on_door_call:
    - logger.log: "Someone rings at the entrance"
```

The thresholds can be changed at runtime in lambdas, for example from a number entity:

```yaml
number:
  - platform: template
    name: "Door Call Voltage"
    optimistic: true
    min_value: 6
    max_value: 30
    step: 0.1
    initial_value: 21.5
    restore_value: true
    on_value:
      - lambda: id(siedle_1n_id).set_call_voltage(x);
```

`set_busy_voltage(float)` works the same way. `get_voltage()` returns the last measured line voltage.

## Binary Sensors
The `siedle_1n` Binary Sensor platform turns on depending on the line state.

| Option         | Description                                                                                      | Required | Default |
|----------------|--------------------------------------------------------------------------------------------------|----------|---------|
| `siedle_1n_id` | ID of the `siedle_1n` component.                                                                 | | |
| `type`         | `door_call`, `call_active` or `connected`.                                                       | ✅ | |
| `auto_off`     | Turns the sensor off after this time, even if the state is still present. `0s` follows the state. | | `0s` |

| Type          | On while                                                     |
|---------------|--------------------------------------------------------------|
| `door_call`   | the bell button of the door station is pressed.              |
| `call_active` | a door call is signalled or the call is active.              |
| `connected`   | the line is connected.                                       |

```yaml
binary_sensor:
  - platform: siedle_1n
    name: "Entrance Doorbell"
    type: door_call
    auto_off: 0.2s
```

## Text Sensors
The `siedle_1n` Text Sensor platform publishes the line state: `not_connected`, `idle`, `door_call` or `call_active`.

```yaml
text_sensor:
  - platform: siedle_1n
    name: "Line State"
```

## Doorman Firmware
The `SIEDLE:1+n` firmware for the Doorman S3 2.x.x uses the component like this:

- **Entrance Doorbell**: detected with the line voltage. Connect terminal 7 and terminal 1 to the bus terminals.
- **Apartment Doorbell**: the storey call, connect the ERT terminal to `ET`.
- **Entrance Door**: a lock that presses the door release button of your in-house telephone with the relay.
- **Door Call Voltage** and **Call Active Voltage**: the thresholds, next to the `Bus Voltage` sensor.

Doorbell pattern events and Ring To Open work like with the other bus systems. There is only one entrance door.
