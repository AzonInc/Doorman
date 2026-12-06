---
description: Complete documentation for the SIEDLE:1+n ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:1+n Component <Badge type="tip" text="siedle_1n" /> <Badge type="warning" text="Experimental" />
The SIEDLE:1+n Component for ESPHome detects door calls of Siedle intercom systems that use the 1+n technology, for example with the in-house telephones HTS 711 and HTS 811.

1+n is not a bus and carries no data. The door station signals a door call with the voltage of the call wire (terminal 7 against terminal 1), and the storey call uses a separate wire (ERT terminal).

| Line state | Voltage | Meaning |
| :----- | :----- | :----- |
| `idle` | 15 to 18 V DC | Nothing happens. |
| `door_call` | around 24 V DC | The bell button of the door station is pressed. |
| `not_connected` | below `min_voltage` | The line is not connected. |

The component samples the line voltage with an ADC sensor and compares it with a threshold.

::: warning
The component is not yet verified on real hardware. The voltages differ between installations, depending on the power supply, the cable length and the number of telephones. Watch the voltage while idle and while someone rings, and adjust `call_voltage` if needed.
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
| `min_voltage`        | Below this voltage the line state is `not_connected`.                                     | | `5V` |
| `debounce_samples`   | Samples in a row that are needed for a state change.                                      | | `2` |
| `update_interval`    | Time between two samples.                                                                 | | `50ms` |
| `on_door_call`       | Automation that runs when the line state changes to `door_call`.                          | | |

`min_voltage` must be lower than `call_voltage`.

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

The threshold can be changed at runtime in lambdas, for example from a number entity:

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

`get_voltage()` returns the last measured line voltage.

## Binary Sensors
The `siedle_1n` Binary Sensor platform turns on depending on the line state.

| Option         | Description                                                                                      | Required | Default |
|----------------|--------------------------------------------------------------------------------------------------|----------|---------|
| `siedle_1n_id` | ID of the `siedle_1n` component.                                                                 | | |
| `type`         | `door_call` or `connected`.                                                                      | ✅ | |
| `auto_off`     | Turns the sensor off after this time, even if the state is still present. `0s` follows the state. | | `0s` |

| Type          | On while                                                     |
|---------------|--------------------------------------------------------------|
| `door_call`   | the bell button of the door station is pressed.              |
| `connected`   | the line is connected.                                       |

```yaml
binary_sensor:
  - platform: siedle_1n
    name: "Entrance Doorbell"
    type: door_call
    auto_off: 0.2s
```

## Text Sensors
The `siedle_1n` Text Sensor platform publishes the line state: `not_connected`, `idle` or `door_call`.

```yaml
text_sensor:
  - platform: siedle_1n
    name: "Line State"
```

## Doorman Firmware
The `SIEDLE:1+n` firmware for the Doorman S3 2.x.x uses the component like this:

- **Entrance Doorbell**: detected with the voltage of the call line. Connect terminal 7 and terminal 1 to the line terminals of Doorman.
- **Apartment Doorbell**: the storey call, connect the ERT terminal to `ET` (0 V idle, around 24 V while pressed).
- **Entrance Door**: a lock that presses the door release button of your in-house telephone with the relay.
- **Door Call Voltage**: the threshold, next to the `Bus Voltage` sensor.

Doorbell pattern events and Ring To Open work like with the bus systems. There is only one entrance door.
