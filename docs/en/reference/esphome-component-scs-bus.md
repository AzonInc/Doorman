---
description: Complete documentation for the SCS:BUS ESPHome component, including setup, configuration, and usage details.
---

# SCS:BUS Component <Badge type="tip" text="scs_bus" /> <Badge type="warning" text="Experimental" />
The SCS:BUS Component for ESPHome allows you to interface with intercom systems that use the SCS bus (BTicino / Legrand, e.g. Tegui door entry systems). It is built like the [TC:BUS](./esphome-component) component: same configuration layout, `on_telegram` trigger, `send` action and listener binary sensors.

It is based on the findings of [MrMarble/tegui-bus-protocol](https://github.com/MrMarble/tegui-bus-protocol) and [krahabb/esphome scs_bridge](https://github.com/krahabb/esphome/wiki/scs_bridge).

::: warning
The named telegram types come from a single Tegui installation and the component is not yet verified on real hardware. Use the [Last Telegram](#text-sensors) sensor and the log to check what your system sends.
:::

::: tip NOTE
This is the only component required for communication on the bus. It can be extended with the [SCS:BUS Device](./esphome-component-scs-bus-device) component, which holds the address of your indoor station.

**Note:** This component requires the Doorman S3 core board 2.3.0 or newer.
:::

## Configuration
The `scs_bus` hub serves as the central component enabling bus communication. It provides the following configuration options:

| Option            | Description                                                                                                       | Required | Default            |
|-------------------|-------------------------------------------------------------------------------------------------------------------|----------|--------------------|
| `id`              | Unique ID for the component.                                                                                      | ✅ | |
| `rx_pin`          | GPIO pin for receiving data. Connected to the comparator output, which is low during a bus pulse.                 | | `GPIO12`, inverted |
| `tx_pin`          | GPIO pin for transmitting data. High loads the bus.                                                               | | `GPIO38` |
| `repeat`          | Number of times a telegram is sent.                                                                               | | `3` |
| `repeat_interval` | Time between the repetitions.                                                                                     | | `10800us` |
| `bus_idle_time`   | Time the bus must be idle before sending.                                                                         | | `4ms` |
| `pulse_width`     | Width of a transmitted pulse (10–80 µs).                                                                          | | `34us` |
| `repeat_filter`   | A repeated telegram is reported only once within this time. `0ms` turns the filter off.                           | | `100ms` |
| `on_telegram`     | Defines actions to be triggered when a telegram is received. Returns a `TelegramData` struct as the `x` variable. | | |

## Number Inputs
The `scs_bus` Number Input platform offers the following configuration options:

| Option             | Description                                                                                                                          | Required | Default |
|--------------------|--------------------------------------------------------------------------------------------------------------------------------------|----------|---------|
| `scs_bus_id`       | ID of the related `scs_bus` instance.                                                                                                | | |
| `entrance_address` | Address Number Input to set the address of the entrance outdoor station. The Doorman firmware learns it in the [setup mode](./esphome-component-scs-bus-device#setup-mode). | | `65535` (not set) |
| `second_entrance_address` | Address Number Input to set the address of the second entrance outdoor station. | | `65535` (not set) |

Addresses are the decimal value of the two address bytes of a telegram, for example `B0A06F88` → `0xA06F` = `41071`. The value is stored in flash.

## Text Sensors
The `scs_bus` Text Sensor component offers the following configuration options:

| Option         | Description                                                                      | Required | Default |
|----------------|----------------------------------------------------------------------------------|----------|---------|
| `bus_telegram` | Displays the most recently received bus telegram as hex, for example `B0A06F88`. | | |

## Binary Sensors
The `scs_bus` Binary Sensor turns on when a matching telegram is received and turns off again after `auto_off`.

::: tip NOTE
You can use **either** `telegram` **or** a combination of `type`, `address` and `payload`, but **not both** simultaneously.
:::

| Option       | Description                                                                    | Required | Default        |
|--------------|--------------------------------------------------------------------------------|----------|----------------|
| `id`         | Unique ID for the binary sensor component.                                     | ✅ | |
| `scs_bus_id` | ID of the related `scs_bus` instance.                                          | | |
| `telegram`   | A specific 4-byte telegram that triggers the binary sensor.                    | | |
| `type`       | [Telegram type](#telegram-types) that triggers the binary sensor.              | | |
| `address`    | 16-bit address to match. Not set or `0xFFFF` matches any address. Templatable. | | any |
| `payload`    | Payload to match. Not set or `0xFF` matches any payload. Templatable.          | | any |
| `auto_off`   | Time period after which the sensor automatically turns off.                    | | `3s` |
| `icon`       | Icon to represent the sensor in the UI.                                        | | `mdi:doorbell` |
| `name`       | Name of the binary sensor.                                                     | | `Doorbell` |

## Callbacks
### Received Telegram <Badge type="tip" text="on_telegram" />
This callback is triggered once per received telegram. It returns a [`TelegramData`](#telegram-data) struct as the `x` variable.

```yaml
scs_bus:
  on_telegram:
    - logger.log:
        format: "type=%s address=0x%04X payload=0x%02X"
        args: ['telegram_type_to_string(x.type)', 'x.address', 'x.payload']
```

## Actions
### Sending Telegrams <Badge type="tip" text="scs_bus.send" />
You can send telegrams on the bus using the `scs_bus.send` action.

::: tip NOTE
You can either use the `telegram` field to send a raw telegram, or use `type` with `address` and optionally `payload`. You cannot use both at the same time.
:::

| Option     | Description                                                              | Required |
|------------|--------------------------------------------------------------------------|----------|
| `telegram` | Raw 4-byte telegram, for example `0x96A06FA4`.                           | |
| `type`     | [Telegram type](#telegram-types) to send.                                | |
| `address`  | 16-bit address. Required with `type`.                                    | |
| `payload`  | Overrides the default payload of the type.                               | |
| `repeat`   | Number of transmissions. Default is the `repeat` value of the component. | |

All options are templatable.

```yaml
on_...:
  - scs_bus.send:
      type: open_door
      address: 0xA06F

  - scs_bus.send:
      telegram: 0x98A06FA4
```

Sending `open_door` without a `payload` also sends `open_door_release` afterwards, as the original indoor stations do.

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ scs_bus ]

scs_bus:
  id: scs_bus_id
  on_telegram:
    - logger.log:
        format: "Received %s"
        args: ['telegram_type_to_string(x.type)']

number:
  - platform: scs_bus
    entrance_address:
      name: "Entrance Door Station Address"

text_sensor:
  - platform: scs_bus
    bus_telegram:
      name: "Last Telegram"

binary_sensor:
  - platform: scs_bus
    name: "Doorbell"
    type: door_call

button:
  - platform: template
    name: "Open Door"
    on_press:
      - scs_bus.send:
          type: open_door
          address: !lambda "return id(scs_bus_id).get_entrance_address();"
```

## Telegram Format
The bus idles at about 26–28 V. A pulse pulls it down by about 5 V for about 34 µs. Data is sent at 9600 baud, a pulse is a `0` bit. Each byte has a start bit, 8 data bits (LSB first) and a stop bit.

```
A8  b1 b2 b3 b4  checksum  A3        checksum = b1 ^ b2 ^ b3 ^ b4
```

A standard telegram is written as the four payload bytes, for example `0xB0A06F88`:

| Field     | Bytes | Example                  |
|-----------|-------|--------------------------|
| `command` | b1    | `0xB0`                   |
| `address` | b2 b3 | `0xA06F` (outdoor panel) |
| `payload` | b4    | `0x88`                   |

## Telegram Data
The `TelegramData` struct is used internally and can also be used in the `on_telegram` callback.

```c++
struct TelegramData {
    uint32_t raw;         // b1..b4 of a standard telegram, 0 otherwise
    TelegramType type;    // TELEGRAM_TYPE_UNKNOWN if unknown
    uint8_t command;      // b1
    uint16_t address;     // b2 b3
    uint8_t payload;      // b4
    bool is_extended;     // more than 4 payload bytes
    bool acknowledged;    // receiver answered with 0xA5
    uint8_t length;       // number of payload bytes
    uint8_t data[29];     // all payload bytes
};
```

## Telegram Types
The type is decoded from the command and payload first, then from the command alone. In the examples `A0 6F` is the outdoor panel and `06 60` is the monitor.

| Type                    | Command | Default payload | Example       | Description |
|-------------------------|---------|-----------------|---------------|-------------|
| `door_call`             | `B0`    | `88`            | `B0 A0 6F 88` | Ring from the street |
| `video_call`            | `B0`    | `98`            | `B0 A0 6F 98` | Handshake after the video button |
| `open_door`             | `96`    | `A4`            | `96 A0 6F A4` | Door opener button, idle |
| `open_door_release`     | `96`    | `A0`            | `96 A0 6F A0` | Follows `open_door` after 25–90 ms |
| `open_door_during_call` | `B6`    | `98`            | `B6 06 60 98` | Door opener button during a call |
| `video`                 | `98`    | `A4`            | `98 A0 6F A4` | Video button (camera on), idle |
| `video_release`         | `98`    | `A0`            | `98 A0 6F A0` | Follow-up of the video button |
| `handshake`             | `A0`    | `06`            | `A0 A0 6F 06` | Video button handshake, payload is the monitor number |
| `session_start`         | `91`    | `88`            | `91 06 60 88` | Start of a session, sent by the monitor |
| `session_established`   | `B2`    | `88`            | `B2 A0 6F 88` | Start of a session, sent by the panel |
| `start_talking`         | `B3`    | `88`            | `B3 06 60 88` | Handset lifted |
| `stop_talking`          | `B5`    | `88`            | `B5 06 60 88` | Handset hung up (monitor address) or session timeout after about 30 s (panel address) |
| `favourite`             | `BD`    | `A0`            | `BD 06 60 A0` | Favourite button |
