# Siedle In-Home Bus Component

ESPHome component for receiving and sending telegrams on the Siedle In-Home Bus (2-wire bus system).

## Hardware

The Siedle In-Home Bus uses a 2-wire bus. A transmission is signalled when the bus level drops to carrier level (~7V). Four GPIO pins are required:

| Pin | Direction | Function |
|-----|-----------|----------|
| `carrier_pin` | Input | Detects bus activity (HIGH = carrier ~7V present) |
| `rx_pin` | Input | Reads data bits from the bus |
| `load_pin` | Output | Pulls bus to carrier level (~7V) when sending |
| `tx_pin` | Output | Encodes data bits (LOW = 1, HIGH = 0) |

## Telegram Format

Each telegram is a 32-bit value with the following bit layout:

```
Bit 31..29  Prolog        (3 bits, always 0b010)
Bit 28..23  Command       (6 bits, 0x00–0x3F)
Bit 22..18  Destination   (5 bits, 0x00–0x1F)
Bit 17..14  Destination Bus (4 bits, 0x0–0xF, default 0x8)
Bit 13..11  Middle        (3 bits, always 0b010)
Bit 10..6   Source        (5 bits, 0x00–0x1F)
Bit  5..2   Source Bus    (4 bits, 0x0–0xF, default 0x8)
Bit  1..0   Epilog        (2 bits, always 0b00)
```

## Configuration

```yaml
siedle_in_home_bus:
  carrier_pin: GPIO18
  rx_pin: GPIO19
  load_pin: GPIO21
  tx_pin: GPIO22
  dump: true          # Log all received telegrams (default: true)
  on_telegram:
    - then:
        - lambda: |-
            ESP_LOGI("bus", "cmd=0x%02X dst=0x%X:0x%02X src=0x%X:0x%02X",
              x.get_command(),
              x.get_destination_bus(), x.get_destination(),
              x.get_source_bus(), x.get_source());
```

### Options

| Option | Required | Default | Description |
|--------|----------|---------|-------------|
| `carrier_pin` | yes | — | GPIO detecting bus carrier level |
| `rx_pin` | yes | — | GPIO reading data bits |
| `load_pin` | yes | — | GPIO pulling bus to carrier level |
| `tx_pin` | yes | — | GPIO encoding data bits |
| `dump` | no | `true` | Log all received telegrams to console |
| `on_telegram` | no | — | Automation triggered on every received telegram |

### `on_telegram` Trigger

Fires for every received telegram. The variable `x` of type `SiedleInHomeBusTelegram` is available with the following methods:

| Method | Returns | Description |
|--------|---------|-------------|
| `x.get_raw()` | `uint32_t` | Complete 32-bit telegram value |
| `x.get_command()` | `uint8_t` | Command field (6 bits) |
| `x.get_destination()` | `uint8_t` | Destination address (5 bits) |
| `x.get_destination_bus()` | `uint8_t` | Destination bus (4 bits) |
| `x.get_source()` | `uint8_t` | Source address (5 bits) |
| `x.get_source_bus()` | `uint8_t` | Source bus (4 bits) |

## Binary Sensor

Publishes `true` when a matching telegram is received, auto-resets after a configurable delay. All filter fields are optional — omitting a field matches any value (wildcard).

```yaml
binary_sensor:
  - platform: siedle_in_home_bus
    name: "Doorbell"
    command: 0x12
    destination: 0x05
    source: 0x08
    # destination_bus: 0x08  # optional, omit to match any
    # source_bus: 0x08       # optional, omit to match any
    auto_off: 3s             # optional, default 3s
```

Matching any telegram with a specific command regardless of source or destination:

```yaml
binary_sensor:
  - platform: siedle_in_home_bus
    name: "Any Door Call"
    command: 0x12
    auto_off: 5s
```

### Binary Sensor Options

| Option | Required | Default | Description |
|--------|----------|---------|-------------|
| `command` | no | — | Command to match (0x00–0x3F), omit for wildcard |
| `destination` | no | — | Destination address to match (0x00–0x1F), omit for wildcard |
| `destination_bus` | no | — | Destination bus to match (0x0–0xF), omit for wildcard |
| `source` | no | — | Source address to match (0x00–0x1F), omit for wildcard |
| `source_bus` | no | — | Source bus to match (0x0–0xF), omit for wildcard |
| `auto_off` | no | `3s` | Time until sensor resets to `false` after triggering |

## Button

Sends a telegram on the bus when pressed. All fields support `!lambda` for runtime values.

```yaml
button:
  - platform: siedle_in_home_bus
    name: "Open Door"
    command: 0x20
    destination: 0x01
    source: 0x08
    # destination_bus: 0x08  # optional, default 0x08
    # source_bus: 0x08       # optional, default 0x08
```

With a dynamic value:

```yaml
button:
  - platform: siedle_in_home_bus
    name: "Custom Command"
    command: !lambda "return id(my_number).state;"
    destination: 0x01
    source: 0x08
```

### Button Options

| Option | Required | Default | Description |
|--------|----------|---------|-------------|
| `command` | yes | — | Command field, 0x00–0x3F (templatable) |
| `destination` | yes | — | Destination address, 0x00–0x1F (templatable) |
| `destination_bus` | no | `0x08` | Destination bus, 0x0–0xF (templatable) |
| `source` | yes | — | Source address, 0x00–0x1F (templatable) |
| `source_bus` | no | `0x08` | Source bus, 0x0–0xF (templatable) |

## `siedle_in_home_bus.send` Action

Sends a telegram on the bus from an automation. Supports both raw values and decoded fields. All decoded fields support `!lambda` for runtime values.

**Raw telegram:**
```yaml
on_press:
  - siedle_in_home_bus.send:
      telegram: 0x4B980A53
```

**With decoded fields:**
```yaml
on_press:
  - siedle_in_home_bus.send:
      command: 0x12
      destination: 0x05
      source: 0x08
      # destination_bus: 0x08  # optional, default 0x08
      # source_bus: 0x08       # optional, default 0x08
```

**With templates:**
```yaml
on_press:
  - siedle_in_home_bus.send:
      command: !lambda "return id(my_number).state;"
      destination: 0x05
      source: 0x08
```

### Send Action Options

Either `telegram` or `command` + `destination` + `source` must be specified. `telegram` and decoded fields cannot be combined.

| Option | Required | Default | Description |
|--------|----------|---------|-------------|
| `telegram` | — | — | Complete 32-bit telegram value (templatable) |
| `command` | — | — | Command field, 0x00–0x3F (templatable) |
| `destination` | — | — | Destination address, 0x00–0x1F (templatable) |
| `destination_bus` | no | `0x08` | Destination bus, 0x0–0xF (templatable) |
| `source` | — | — | Source address, 0x00–0x1F (templatable) |
| `source_bus` | no | `0x08` | Source bus, 0x0–0xF (templatable) |

## Named Telegram Types

`siedle_in_home_bus.send`, the binary sensor and the button accept `type` instead of `command`, and `x.get_type()` returns the decoded type in `on_telegram`.

```yaml
- siedle_in_home_bus.send:
    type: open_door
    destination: 0x1C
    source: 0x04
```

Available types: `door_call`, `open_door`, `light`, `start_talking`, `stop_talking`, `callback`, `on_bus`, `online`, `segment`, `address_request`, `address_confirm`, `delete_addresses`, `programming_mode_start`, `programming_mode_stop`, `programming_mode_device`.

## Door station addresses

The address of the door station is not part of the component. Keep it in a template number and pass it to the binary sensors, locks and actions with a lambda. This way you can add a number for every door.

```yaml
number:
  - platform: template
    id: entrance_door_station_address
    name: "Entrance Station Address"
    mode: BOX
    min_value: 0
    max_value: 255
    step: 1
    initial_value: 255
    optimistic: true
    restore_value: true

binary_sensor:
  - platform: siedle_in_home_bus
    name: "Entrance Doorbell"
    type: door_call
    address: !lambda "return id(entrance_door_station_address).state;"
```

`255` = not set, binary sensors then match any address. The Doorman firmware learns the entrance address in the setup mode.

## Device Component

The `siedle_in_home_bus_device` component holds the address of your indoor station and adds a lock, device binary sensors and the `siedle_in_home_bus_device.send` / `siedle_in_home_bus_device.open_door` actions.

Full documentation: `docs/en/reference/esphome-component-siedle-in-home-bus.md` and `docs/en/reference/esphome-component-siedle-in-home-bus-device.md`.

## Text Sensor

```yaml
text_sensor:
  - platform: siedle_in_home_bus
    bus_telegram:
      name: "Last Telegram"
```

Publishes every received telegram as 8 hex digits.
