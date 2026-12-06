# SCS Bus Component

ESPHome component for receiving and sending telegrams on the SCS bus (BTicino / Legrand), as used by Tegui door entry systems. It is built like the `tc_bus` component: same config layout, `on_telegram` trigger, `send` action and listener binary sensors.

Based on the findings of [MrMarble/tegui-bus-protocol](https://github.com/MrMarble/tegui-bus-protocol) and [krahabb/esphome scs_bridge](https://github.com/krahabb/esphome/wiki/scs_bridge).

## Hardware

| Pin | Default | Function |
|-----|---------|----------|
| `rx_pin` | `GPIO12`, inverted | Comparator output (U5, core board 2.3.0), low during a bus pulse |
| `tx_pin` | `GPIO38` | Q4 IRLML0040 + 100 Ω, high = bus loaded |

Physical layer:
- The bus idles at about 26–28 V.
- A pulse pulls it down by about 5–6 V for about 34 µs.
- The bus runs at 9600 baud.
- A bit 0 is a pulse; a bit 1 is no pulse.
- Each byte has a start bit, 8 data bits (LSB first) and a stop bit.
- Every byte resyncs on its own start pulse.

## Telegram Format

```
A8  b1 b2 b3 b4  checksum  A3        checksum = b1 ^ b2 ^ b3 ^ b4
```

Door entry systems send every frame 3 times, about 10.8 ms apart. The component reports a repeated frame only once (`repeat_filter`).

A standard telegram is the 4-byte payload written as one value, for example `0xB0A06F88`:

| Field | Bytes | Example |
|-------|-------|---------|
| `command` | b1 | `0xB0` |
| `address` | b2 b3 | `0xA06F` (outdoor panel) |
| `payload` | b4 | `0x88` |

Extended frames (8 payload bytes) are received with `is_extended = true` and `raw = 0`. All payload bytes are in `x.data` / `x.length`.

### Named Commands

All frames come from one Tegui installation (monitor 374494, N=6), see [protocol.md](https://github.com/MrMarble/tegui-bus-protocol/blob/main/docs/protocol.md). `A0 6F` is the outdoor panel, `06 60` is the monitor.

| Type | Cmd | Default payload | Seen frame | Meaning | Status |
|------|-----|-----------------|------------|---------|--------|
| `door_call` | `B0` | `88` | `B0 A0 6F 88` | Ring from the street | verified |
| `video_call` | `B0` | `98` | `B0 A0 6F 98` | Handshake after the video button | single |
| `open_door` | `96` | `A4` | `96 A0 6F A4` | Lock button, idle | verified |
| `open_door_release` | `96` | `A0` | `96 A0 6F A0` | Second batch 25–90 ms after `open_door` | verified |
| `open_door_during_call` | `B6` | `98` | `B6 06 60 98` | Lock button during a call | single |
| `video` | `98` | `A4` | `98 A0 6F A4` | Video button (camera on), idle | verified |
| `video_release` | `98` | `A0` | `98 A0 6F A0` | Follow-up of the video button | single |
| `handshake` | `A0` | `06` | `A0 A0 6F 06` | Video button handshake, payload = monitor number | single |
| `session_start` | `91` | `88` | `91 06 60 88` | Start of a video session, from the monitor | verified |
| `session_established` | `B2` | `88` | `B2 A0 6F 88` | Start of a video session, from the panel | verified |
| `start_talking` | `B3` | `88` | `B3 06 60 88` | Handset up | verified |
| `stop_talking` | `B5` | `88` | `B5 06 60 88` / `B5 A0 6F 88` | Handset down (monitor) / session timeout after ~30 s (panel) | verified |
| `favourite` | `BD` | `A0` | `BD 06 60 A0` | Favourite button | single |

The type is decoded from the command and payload first, then from the command alone. Use `address` to tell the sender apart, for example `stop_talking` with `address: 0xA06F` for the session timeout.

Sequences seen on the bus:

```
Street call:   B0 A0 6F 88 -> +246 ms 91 06 60 88 -> +679 ms B2 A0 6F 88 -> +29 s B5 A0 6F 88
Video button:  98 A0 6F A4 -> A0 A0 6F 06 -> 98 A0 6F A0 -> A0 A0 6F 06 -> B0 A0 6F 98
               -> 91 06 60 88 -> B2 A0 6F 88 -> +29 s B5 A0 6F 88, B5 06 60 88
Handset:       B3 06 60 88 when lifted, B5 06 60 88 when hung up
Door open:     3x 96 A0 6F A4, 25-90 ms pause, 3x 96 A0 6F A0
```

Addresses depend on the installation. Check the log or the `bus_telegram` text sensor to find yours.

Sending `open_door` without a `payload` also sends `open_door_release` afterwards, as the original indoor stations do.

## Configuration

```yaml
scs_bus:
  id: scs_bus_id
  # rx_pin, tx_pin and timing are optional, defaults shown
  # rx_pin:
  #   number: GPIO12
  #   inverted: true
  # tx_pin: GPIO38
  # repeat: 3
  # repeat_interval: 10800us
  # bus_idle_time: 4ms
  # pulse_width: 34us
  # repeat_filter: 100ms
  on_telegram:
    - logger.log:
        format: "type=%s address=0x%04X payload=0x%02X"
        args: ['telegram_type_to_string(x.type)', 'x.address', 'x.payload']
    - if:
        condition:
          lambda: 'return x.type == TELEGRAM_TYPE_DOOR_CALL;'
        then:
          - logger.log: "Someone rang"
```

### `on_telegram`

Fires once per received telegram. `x` is a `TelegramData`:

| Field | Type | Description |
|-------|------|-------------|
| `raw` | `uint32_t` | b1..b4 of a standard frame, `0` otherwise |
| `type` | `TelegramType` | Decoded named command, `TELEGRAM_TYPE_UNKNOWN` if unknown |
| `command` | `uint8_t` | b1 |
| `address` | `uint16_t` | b2 b3 |
| `payload` | `uint8_t` | b4 |
| `is_extended` | `bool` | More than 4 payload bytes |
| `acknowledged` | `bool` | Receiver answered with `0xA5` (SCS lighting) |
| `length`, `data` | | All payload bytes |

## Actions

### `scs_bus.send`

Send by named command:

```yaml
- scs_bus.send:
    type: open_door
    address: 0xA06F
```

Send a raw telegram:

```yaml
- scs_bus.send:
    telegram: 0x98A06FA4
```

| Option | Description |
|--------|-------------|
| `telegram` | Raw 4-byte telegram. Cannot be combined with `type`, `address` or `payload` |
| `type` | Named command |
| `address` | 16-bit address, required with `type` |
| `payload` | Overrides the default parameter of the type |
| `repeat` | Number of transmissions. Default is the `repeat` value of the component |

All options are templatable.

Extended or other payloads can be sent from a lambda:

```yaml
- lambda: 'id(scs_bus_id).send_payload({0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08});'
```

## Binary Sensor

Turns on when a matching telegram is received. It turns off again after `auto_off`.

```yaml
binary_sensor:
  - platform: scs_bus
    name: "Doorbell"
    type: door_call
    address: 0xA06F   # optional, not set = any address
  - platform: scs_bus
    name: "Handset Up"
    telegram: 0xB3066088
    auto_off: 1s
```

| Option | Default | Description |
|--------|---------|-------------|
| `telegram` | | Raw telegram to match |
| `type` | | Named command to match |
| `address` | any | Address to match, `0xFFFF` = any |
| `payload` | any | Payload to match, `0xFF` = any |
| `auto_off` | `3s` | Time until the sensor turns off |

## Text Sensor

```yaml
text_sensor:
  - platform: scs_bus
    bus_telegram:
      name: "Last Bus Telegram"
```

Publishes every received telegram as hex, for example `B0A06F88`.

## Door station addresses

The address of the outdoor station is not part of the component. Keep it in a template number and pass it to the binary sensors, locks and actions with a lambda. This way you can add a number for every door.

```yaml
number:
  - platform: template
    id: entrance_door_station_address
    name: "Entrance Station Address"
    mode: BOX
    min_value: 0
    max_value: 65535
    step: 1
    initial_value: 65535
    optimistic: true
    restore_value: true

binary_sensor:
  - platform: scs_bus
    name: "Entrance Doorbell"
    type: door_call
    address: !lambda "return id(entrance_door_station_address).state;"
```

`65535` = not set, binary sensors then match any address. The Doorman firmware learns the entrance address in the setup mode.

## Device Component

The `scs_bus_device` component holds the address of your indoor station and adds a lock, device binary sensors and the `scs_bus_device.send` / `scs_bus_device.open_door` actions.

Full documentation: `docs/en/reference/esphome-component-scs-bus.md` and `docs/en/reference/esphome-component-scs-bus-device.md`.
