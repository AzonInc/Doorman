---
description: Complete documentation for the SIEDLE:1+n ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:1+n Component <Badge type="tip" text="siedle_1n" /> <Badge type="warning" text="Experimental" />
The SIEDLE:1+n Component for ESPHome detects door calls of Siedle intercom systems that use the 1+n technology, for example with the in-house telephones HTS 711 and HTS 811.

1+n is not a bus and carries no data. The door station signals a door call with the voltage of the call wire (terminal 7 against terminal 1), and the storey call uses a separate wire (ERT terminal).

| Line state | Voltage | Meaning |
| :----- | :----- | :----- |
| `idle` | around 15 V DC | Nothing happens. |
| `door_call` | around 24 V DC | The bell button of the door station is pressed. |

The detection circuit of the Doorman S3 core board turns the line voltage into a digital signal, it triggers at around 15.5 V. The component reads that signal and debounces it.

::: warning
The component is not yet verified on real hardware. The voltages differ between installations, depending on the power supply, the cable length and the number of telephones. The Siedle system manual gives an idle voltage of 18 V, which is above the trigger voltage of the circuit. If the `Line State` stays at `door_call`, check the `Bus Voltage` sensor while idle.
:::

::: tip DOOR RELEASE
The door is opened with the relay of Doorman. Connect the relay to the door release contact `c` / `Tö`, the `Entrance Door` lock of the Doorman firmware then closes that contact. The component itself only reads the call line.
:::

## Configuration
| Option             | Description                                                                              | Required | Default |
|--------------------|------------------------------------------------------------------------------------------|----------|---------|
| `id`               | Unique ID for the component.                                                             | ✅ | |
| `pin`              | GPIO pin of the call line detection. Active while the bell button is pressed.            | ✅ | |
| `debounce_samples` | Samples in a row that are needed for a state change.                                     | | `3` |
| `update_interval`  | Time between two samples.                                                                | | `10ms` |
| `on_door_call`     | Automation that runs when the line state changes from `idle` to `door_call`.             | | |

Use `inverted: true` in the pin configuration if your circuit is low during a door call.

```yaml
siedle_1n:
  id: siedle_1n_id
  pin: GPIO9
  on_door_call:
    - logger.log: "Someone rings at the entrance"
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

## Doorman Firmware
The `SIEDLE:1+n` firmware for the Doorman S3 2.x.x uses the component like this:

- **Entrance Doorbell**: detected with the call line on GPIO9. Connect terminal 7 and terminal 1 to the line terminals of Doorman.
- **Apartment Doorbell**: the storey call, connect the ERT terminal to `ET` (0 V idle, around 24 V while pressed).
- **Entrance Door**: a lock that closes the door release contact `c` / `Tö` with the relay.
- **Door Release Duration**: how long the relay stays closed, 3 seconds by default.

Doorbell pattern events and Ring To Open work like with the bus systems. There is only one entrance door.
