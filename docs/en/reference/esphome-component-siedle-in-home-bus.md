---
description: Complete documentation for the Siedle In-Home Bus ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:IN-HOME-BUS Component <Badge type="tip" text="siedle_in_home_bus" /> <Badge type="warning" text="Experimental" />
The Siedle In-Home Bus Component for ESPHome allows you to receive and send telegrams on the [Siedle](https://www.siedle.de/) In-Home bus (2-wire bus system). Newer [Jung](https://www.jung-group.com/) intercoms with Siedle system technology use the same bus and should be compatible as well.

::: tip NOTE
This is the only component required for communication on the bus. It can be extended with the [SIEDLE:IN-HOME-BUS Device](./esphome-component-siedle-in-home-bus-device) component, which holds the address of your indoor station.

**Note:** This component requires the Doorman S3 core board 2.1.0 or newer.
:::

## Configuration
The `siedle_in_home_bus` hub serves as the central component enabling bus communication. It provides the following configuration options:

| Option        | Description                                                                                                                  | Required | Default |
|---------------|------------------------------------------------------------------------------------------------------------------------------|----------|---------|
| `id`          | Unique ID for the component.                                                                                                 | | |
| `carrier_pin` | GPIO pin that detects bus activity (high = carrier level of about 7 V present).                                              | ✅ | |
| `rx_pin`      | GPIO pin that reads the data bits.                                                                                           | ✅ | |
| `load_pin`    | GPIO pin that pulls the bus to carrier level when sending.                                                                   | ✅ | |
| `tx_pin`      | GPIO pin that encodes the data bits.                                                                                         | ✅ | |
| `dump`        | Log all received telegrams.                                                                                                   | | `true` |
| `on_telegram`  | Defines actions to be triggered when a telegram is received. Returns a [`SiedleInHomeBusTelegram`](#telegram-data) object as the `x` variable. | | |

## Number Inputs
The `siedle_in_home_bus` Number Input platform offers the following configuration options:

| Option                  | Description                                                                                                                       | Required | Default |
|-------------------------|-----------------------------------------------------------------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                                                                                  | | |
| `entrance_address`      | Address Number Input to set the address of the entrance door station. The Doorman firmware learns it in the [setup mode](./esphome-component-siedle-in-home-bus-device#setup-mode). | | `255` (not set) |
| `second_entrance_address`      | Address Number Input to set the address of the second entrance outdoor station. | | `255` (not set) |

Addresses are `0`–`31`. The value is stored in flash. Read it in lambdas with the state of the number entity, for example `id(entrance_door_station_address).state`.

## Text Sensors
The `siedle_in_home_bus` Text Sensor component offers the following configuration options:

| Option                  | Description                                                                      | Required | Default |
|-------------------------|----------------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                                 | | |
| `bus_telegram`           | Displays the most recently received telegram as hex, for example `58B21288`.      | | |

## Binary Sensors
The `siedle_in_home_bus` Binary Sensor detects binary states such as doorbell presses. It turns on when a matching telegram is received and turns off again after `auto_off`.

### Base Options
| Option                  | Description                                      | Required | Default |
|-------------------------|--------------------------------------------------|----------|---------|
| `id`                    | Unique ID for the binary sensor component.       | | |
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance. | | |
| `name`                  | Name of the binary sensor.                       | | |

### Telegram Options
::: tip NOTE
All filter options are optional, an option that is not set matches any value. You can use **either** `type` **or** `command`, but **not both** simultaneously.
:::

| Option            | Description                                                                                                     | Required | Default |
|-------------------|-----------------------------------------------------------------------------------------------------------------|----------|---------|
| `auto_off`        | Time period after which the sensor automatically turns off, useful for momentary signals like doorbell presses. | | `3s` |
| `type`            | [Telegram type](#telegram-types) that triggers the binary sensor. Cannot be used with `command`.                | | any |
| `command`         | Command code (`0x00`–`0x3F`) that triggers the binary sensor. Templatable.                                      | | any |
| `destination`     | Destination address that serves as a condition. `0xFF` matches any. Templatable.                                | | any |
| `destination_bus` | Destination bus that serves as a condition. `0xFF` matches any. Templatable.                                    | | any |
| `source`          | Source address that serves as a condition. `0xFF` matches any. Templatable.                                     | | any |
| `source_bus`      | Source bus that serves as a condition. `0xFF` matches any. Templatable.                                         | | any |

::: code-group
```yaml [Telegram Type]
binary_sensor:
  - platform: siedle_in_home_bus
    name: "Entrance Doorbell"
    type: door_call
    source: 0x1C
    destination: 0x04
```

```yaml [Command Code]
binary_sensor:
  - platform: siedle_in_home_bus
    name: "Entrance Doorbell"
    command: 0x31
    source: 0x1C
    destination: 0x04
```
:::

## Buttons
The `siedle_in_home_bus` Button sends a telegram when pressed.

::: tip NOTE
You can use **either** `type` **or** `command`, but **not both** simultaneously. One of them is required.
:::

| Option                  | Description                                      | Required | Default |
|-------------------------|--------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance. | | |
| `type`                  | [Telegram type](#telegram-types) to send.        | | |
| `command`               | Command code to send. Templatable.               | | |
| `destination`           | Destination address. Templatable.                | ✅ | |
| `destination_bus`       | Destination bus. Templatable.                    | | `0x08` |
| `source`                | Source address. Templatable.                     | ✅ | |
| `source_bus`            | Source bus. Templatable.                         | | `0x08` |

::: code-group
```yaml [Telegram Type]
button:
  - platform: siedle_in_home_bus
    name: "Open Door"
    type: open_door
    destination: 0x1C
    source: 0x04
```

```yaml [Command Code]
button:
  - platform: siedle_in_home_bus
    name: "Open Door"
    command: 0x0C
    destination: 0x1C
    source: 0x04
```
:::

## Callbacks
### Received Telegram <Badge type="tip" text="on_telegram" />
This callback allows you to utilize the [SiedleInHomeBusTelegram](#telegram-data) object, accessible as the `x` variable. It is triggered for every received telegram.

```yaml
on_telegram:
  - lambda: |-
      ESP_LOGD("TAG", "Received Telegram Type: %s", telegram_type_to_string(x.get_type()));

      if (x.get_type() == TELEGRAM_TYPE_OPEN_DOOR) {
        ESP_LOGD("TAG", "Opened Door of door station %i", x.get_destination());
      }
```

## Actions
### Sending Telegrams <Badge type="tip" text="siedle_in_home_bus.send" />
You can send telegrams on the bus using this action.

::: tip NOTE
You can either use the `telegram` field to send a specific telegram or use `type` / `command` together with `destination` and `source` to build one. **Both cannot be used at the same time**.
:::

| Option            | Description                                             | Required | Default |
|-------------------|---------------------------------------------------------|----------|---------|
| `telegram`        | Raw 32-bit telegram, for example `0x46721120`.          | | |
| `type`            | [Telegram type](#telegram-types) to send.               | | |
| `command`         | Command code to send. Cannot be combined with `type`.   | | |
| `destination`     | Destination address. Required with `type` or `command`. | | |
| `destination_bus` | Destination bus.                                        | | `0x08` |
| `source`          | Source address. Required with `type` or `command`.      | | |
| `source_bus`      | Source bus.                                             | | `0x08` |

All options are templatable.

::: code-group
```yaml [Telegram Builder]
on_...:
  - siedle_in_home_bus.send:
      type: open_door
      destination: 0x1C
      source: 0x04
```

```yaml [Telegram Builder (command)]
on_...:
  - siedle_in_home_bus.send:
      command: 0x0C
      destination: 0x1C
      source: 0x04
```

```yaml [Raw Telegram]
on_...:
  - siedle_in_home_bus.send:
      telegram: 0x46721120
```
:::

## Example YAML Configuration
This is an example configuration for the component in ESPHome:

```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ siedle_in_home_bus ]

# SIEDLE:IN-HOME-BUS configuration
siedle_in_home_bus:
  id: my_siedle_in_home_bus
  carrier_pin: GPIO9
  load_pin: GPIO5
  rx_pin:
    number: GPIO11
    inverted: true
  tx_pin: GPIO6
  on_telegram:
    - logger.log: "Received telegram from bus!"

text_sensor:
  - platform: siedle_in_home_bus
    bus_telegram:
      name: "Last Bus Telegram"

# Address of the door station, 255 = not set
number:
  - platform: siedle_in_home_bus
    entrance_address:
      id: entrance_door_station_address
      name: "Entrance Station Address"

# Binary sensor for doorbell press
binary_sensor:
  - platform: siedle_in_home_bus
    id: doorbell_sensor_command
    name: "Door Station Doorbell (command)"
    command: 0x31
    auto_off: 2s

  - platform: siedle_in_home_bus
    id: doorbell_sensor_parser
    name: "Door Station Doorbell (parser)"
    type: door_call
    source: !lambda "return id(entrance_door_station_address).state;"
    auto_off: 2s

  - platform: siedle_in_home_bus
    id: door_opener_sensor
    name: "Someone opened a door"
    type: open_door

# Sending telegrams
button:
  - platform: template
    name: "Open Door (raw)"
    on_press:
      - siedle_in_home_bus.send:
          telegram: 0x46721120

  - platform: template
    name: "Open Door (builder)"
    on_press:
      - siedle_in_home_bus.send:
          type: open_door
          destination: !lambda "return id(entrance_door_station_address).state;"
          source: 0x04
```

## Telegram Format
Each telegram is a 32-bit value:

```
Bit 31..29  Prolog          (3 bits, always 0b010)
Bit 28..23  Command         (6 bits, 0x00-0x3F)
Bit 22..18  Destination     (5 bits, 0x00-0x1F)
Bit 17..14  Destination Bus (4 bits, 0x0-0xF, default 0x8)
Bit 13..11  Middle          (3 bits, always 0b010)
Bit 10..6   Source          (5 bits, 0x00-0x1F)
Bit  5..2   Source Bus      (4 bits, 0x0-0xF, default 0x8)
Bit  1..0   Epilog          (2 bits, always 0b00)
```

## Telegram Data
The `SiedleInHomeBusTelegram` class is used internally and can also be used in the `on_telegram` callback.

| Method                    | Returns        | Description |
|---------------------------|----------------|-------------|
| `x.get_raw()`             | `uint32_t`     | Complete 32-bit telegram |
| `x.get_type()`            | `TelegramType` | Decoded [telegram type](#telegram-types), `TELEGRAM_TYPE_UNKNOWN` if unknown |
| `x.get_command()`         | `uint8_t`      | Command (6 bits) |
| `x.get_destination()`     | `uint8_t`      | Destination address (5 bits) |
| `x.get_destination_bus()` | `uint8_t`      | Destination bus (4 bits) |
| `x.get_source()`          | `uint8_t`      | Source address (5 bits) |
| `x.get_source_bus()`      | `uint8_t`      | Source bus (4 bits) |

## Telegram Types
You can use telegram types in binary sensors, buttons and also when [sending telegrams](#sending-telegrams). The types were collected by the community from several installations. Types marked with *(assumed)* were only seen during programming and their meaning is an assumption.

| Type | Command | Description |
|---|---------|-------------|
| `door_call` <Badge type="tip" text="TELEGRAM_TYPE_DOOR_CALL" /> | `0x31`  | Door station calls an indoor station |
| `open_door` <Badge type="tip" text="TELEGRAM_TYPE_OPEN_DOOR" /> | `0x0C`  | Indoor station opens the door |
| `light` <Badge type="tip" text="TELEGRAM_TYPE_LIGHT" /> | `0x2C`  | Indoor station switches the light, destination `0x00` |
| `start_talking` <Badge type="tip" text="TELEGRAM_TYPE_START_TALKING" /> | `0x01`  | Audio on |
| `stop_talking` <Badge type="tip" text="TELEGRAM_TYPE_STOP_TALKING" /> | `0x21`  | Audio off |
| `callback` <Badge type="tip" text="TELEGRAM_TYPE_CALLBACK" /> | `0x39`  | Indoor station calls the door station back |
| `on_bus` <Badge type="tip" text="TELEGRAM_TYPE_ON_BUS" /> | `0x28`  | Device announces itself *(assumed)* |
| `online` <Badge type="tip" text="TELEGRAM_TYPE_ONLINE" /> | `0x0E`  | Device is online *(assumed)* |
| `segment` <Badge type="tip" text="TELEGRAM_TYPE_SEGMENT" /> | `0x10`  | Bus controller segment telegram *(assumed)* |
| `address_request` <Badge type="tip" text="TELEGRAM_TYPE_ADDRESS_REQUEST" /> | `0x33`  | Address check *(assumed)* |
| `address_confirm` <Badge type="tip" text="TELEGRAM_TYPE_ADDRESS_CONFIRM" /> | `0x24`  | Address confirmed by the bus controller *(assumed)* |
| `delete_addresses` <Badge type="tip" text="TELEGRAM_TYPE_DELETE_ADDRESSES" /> | `0x1C`  | Bus controller deletes addresses *(assumed)* |
| `programming_mode_start` <Badge type="tip" text="TELEGRAM_TYPE_PROGRAMMING_MODE_START" /> | `0x30`  | Bus controller starts the programming mode |
| `programming_mode_stop` <Badge type="tip" text="TELEGRAM_TYPE_PROGRAMMING_MODE_STOP" /> | `0x08`  | Bus controller stops the programming mode |
| `programming_mode_device` <Badge type="tip" text="TELEGRAM_TYPE_PROGRAMMING_MODE_DEVICE" /> | `0x3A`  | Device enters the programming mode *(assumed)* |
