---
description: Complete documentation for the Siedle In-Home Bus ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:IN-HOME-BUS Component <Badge type="tip" text="siedle_in_home_bus" /> <Badge type="warning" text="Experimental" />
The Siedle In-Home Bus Component for ESPHome allows you to receive and send messages on the [Siedle](https://www.siedle.de/) In-Home bus (2-wire bus system).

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
| `dump`        | Log all received messages.                                                                                                   | | `true` |
| `on_message`  | Defines actions to be triggered when a message is received. Returns a `SiedleInHomeBusMessage` object as the `msg` variable. | | |

## Number Inputs
The `siedle_in_home_bus` Number Input platform offers the following configuration options:

| Option                  | Description                                                                                                                       | Required | Default |
|-------------------------|-----------------------------------------------------------------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                                                                                  | | |
| `entrance_address`      | Address Number Input to set the address of the entrance door station. The Doorman firmware learns it in the [setup mode](./esphome-component-siedle-in-home-bus-device#setup-mode). | | `255` (not set) |
| `second_entrance_address`      | Address Number Input to set the address of the second entrance outdoor station. | | `255` (not set) |

Addresses are `0`–`31`. The value is stored in flash.

## Text Sensors
The `siedle_in_home_bus` Text Sensor component offers the following configuration options:

| Option                  | Description                                                                      | Required | Default |
|-------------------------|----------------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                                 | | |
| `bus_message`           | Displays the most recently received message as hex, for example `58B21288`.      | | |

## Binary Sensors
The `siedle_in_home_bus` Binary Sensor turns on when a matching message is received and turns off again after `auto_off`. All filter options are optional, an option that is not set matches any value.

| Option                  | Description                                                                 | Required | Default |
|-------------------------|-----------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                            | | |
| `type`                  | [Message type](#message-types) to match. Cannot be combined with `command`. | | any |
| `command`               | Command code to match (`0x00`–`0x3F`). Templatable.                         | | any |
| `destination`           | Destination address to match. `0xFF` matches any. Templatable.              | | any |
| `destination_bus`       | Destination bus to match. `0xFF` matches any. Templatable.                  | | any |
| `source`                | Source address to match. `0xFF` matches any. Templatable.                   | | any |
| `source_bus`            | Source bus to match. `0xFF` matches any. Templatable.                       | | any |
| `auto_off`              | Time period after which the sensor automatically turns off.                 | | `3s` |

## Buttons
The `siedle_in_home_bus` Button sends a message when pressed.

| Option                  | Description                                                                     | Required | Default |
|-------------------------|---------------------------------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.                                | | |
| `type`                  | [Message type](#message-types) to send. Either `type` or `command` is required. | | |
| `command`               | Command code to send. Templatable.                                              | | |
| `destination`           | Destination address. Templatable.                                               | ✅ | |
| `destination_bus`       | Destination bus. Templatable.                                                   | | `0x08` |
| `source`                | Source address. Templatable.                                                    | ✅ | |
| `source_bus`            | Source bus. Templatable.                                                        | | `0x08` |

## Callbacks
### Received Message <Badge type="tip" text="on_message" />
This callback is triggered for every received message. It returns a `SiedleInHomeBusMessage` object as the `msg` variable.

| Method                      | Returns       | Description |
|-----------------------------|---------------|-------------|
| `msg.get_raw()`             | `uint32_t`    | Complete 32-bit message |
| `msg.get_type()`            | `MessageType` | Decoded [message type](#message-types), `MESSAGE_TYPE_UNKNOWN` if unknown |
| `msg.get_command()`         | `uint8_t`     | Command (6 bits) |
| `msg.get_destination()`     | `uint8_t`     | Destination address (5 bits) |
| `msg.get_destination_bus()` | `uint8_t`     | Destination bus (4 bits) |
| `msg.get_source()`          | `uint8_t`     | Source address (5 bits) |
| `msg.get_source_bus()`      | `uint8_t`     | Source bus (4 bits) |

```yaml
siedle_in_home_bus:
  on_message:
    - logger.log:
        format: "type=%s dst=0x%02X src=0x%02X"
        args: ['message_type_to_string(msg.get_type())', 'msg.get_destination()', 'msg.get_source()']
```

## Actions
### Sending Messages <Badge type="tip" text="siedle_in_home_bus.send" />
You can send messages on the bus using the `siedle_in_home_bus.send` action.

::: tip NOTE
Use **either** `raw`, **or** `type` / `command` together with `destination` and `source`.
:::

| Option            | Description                                             | Required | Default |
|-------------------|---------------------------------------------------------|----------|---------|
| `raw`             | Complete 32-bit message.                                | | |
| `type`            | [Message type](#message-types) to send.                 | | |
| `command`         | Command code to send. Cannot be combined with `type`.   | | |
| `destination`     | Destination address. Required with `type` or `command`. | | |
| `destination_bus` | Destination bus.                                        | | `0x08` |
| `source`          | Source address. Required with `type` or `command`.      | | |
| `source_bus`      | Source bus.                                             | | `0x08` |

All options are templatable.

```yaml
on_...:
  - siedle_in_home_bus.send:
      type: open_door
      destination: 0x1C
      source: 0x04
```

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ siedle_in_home_bus ]

siedle_in_home_bus:
  id: siedle_in_home_bus_id
  carrier_pin: GPIO9
  load_pin: GPIO5
  rx_pin:
    number: GPIO11
    inverted: true
  tx_pin: GPIO6

number:
  - platform: siedle_in_home_bus
    entrance_address:
      name: "Entrance Station Address"

binary_sensor:
  - platform: siedle_in_home_bus
    name: "Doorbell"
    type: door_call
```

## Message Format
Each message is a 32-bit value:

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

## Message Types
The types were collected by the community from several installations. Types marked with *(assumed)* were only seen during programming and their meaning is an assumption.

| Type                      | Command | Description |
|---------------------------|---------|-------------|
| `door_call`               | `0x31`  | Door station calls an indoor station |
| `open_door`               | `0x0C`  | Indoor station opens the door |
| `light`                   | `0x2C`  | Indoor station switches the light, destination `0x00` |
| `start_talking`           | `0x01`  | Audio on |
| `stop_talking`            | `0x21`  | Audio off |
| `callback`                | `0x39`  | Indoor station calls the door station back |
| `on_bus`                  | `0x28`  | Device announces itself *(assumed)* |
| `online`                  | `0x0E`  | Device is online *(assumed)* |
| `segment`                 | `0x10`  | Bus controller segment message *(assumed)* |
| `address_request`         | `0x33`  | Address check *(assumed)* |
| `address_confirm`         | `0x24`  | Address confirmed by the bus controller *(assumed)* |
| `delete_addresses`        | `0x1C`  | Bus controller deletes addresses *(assumed)* |
| `programming_mode_start`  | `0x30`  | Bus controller starts the programming mode |
| `programming_mode_stop`   | `0x08`  | Bus controller stops the programming mode |
| `programming_mode_device` | `0x3A`  | Device enters the programming mode *(assumed)* |
