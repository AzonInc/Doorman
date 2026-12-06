---
description: Complete documentation for the SCS:BUS Device ESPHome component, including setup, configuration, and usage details.
---

# SCS:BUS Device Component <Badge type="tip" text="scs_bus_device" /> <Badge type="warning" text="Experimental" />
This component extends the [SCS:BUS](./esphome-component-scs-bus) base component and represents a single device on the bus, usually the indoor station (monitor) of your apartment. It stores the address of the device and uses it to match received telegrams and to send telegrams in its name.

## Configuration
The `scs_bus_device` component offers the following configuration options:

| Option       | Description                                       | Required | Default          |
|--------------|---------------------------------------------------|----------|------------------|
| `id`         | Unique ID for the component.                      | ✅ | |
| `scs_bus_id` | ID of the related `scs_bus` instance.             | | |
| `type`       | Device type. Available options: `indoor_station`. | | `indoor_station` |

## Number Inputs
The `scs_bus_device` Number Input platform offers the following configuration options:

| Option              | Description                                            | Required | Default |
|---------------------|--------------------------------------------------------|----------|---------|
| `scs_bus_device_id` | ID of the related `scs_bus_device` instance.           | | |
| `address`           | Address Number Input to set the address of the device. | | `65535` (not set) |

The address is the decimal value of the two address bytes of a telegram sent by your indoor station, for example `91066088` → `0x0660` = `1632`. It is stored in flash.

::: tip
The Doorman firmware learns the address with the setup mode, like with TC:BUS: turn it on and ring at the entrance.
:::

## Binary Sensors
The `scs_bus_device` Binary Sensor turns on when a telegram of the given type is received for the device and turns off again after `auto_off`.

| Option              | Description                                                                                   | Required | Default        |
|---------------------|-----------------------------------------------------------------------------------------------|----------|----------------|
| `id`                | Unique ID for the binary sensor component.                                                    | ✅ | |
| `scs_bus_device_id` | ID of the related `scs_bus_device` instance.                                                  | | |
| `type`              | [Telegram type](./esphome-component-scs-bus#telegram-types) that triggers the binary sensor.  | ✅ | |
| `address`           | Address to match. Not set = address of the device. `0xFFFF` matches any address. Templatable. | | device address |
| `payload`           | Payload to match. Not set or `0xFF` matches any payload. Templatable.                         | | any |
| `auto_off`          | Time period after which the sensor automatically turns off.                                   | | `3s` |
| `icon`              | Icon to represent the sensor in the UI.                                                       | | `mdi:doorbell` |
| `name`              | Name of the binary sensor.                                                                    | | `Doorbell` |

::: tip NOTE
An SCS telegram carries only one address. Telegrams sent by the outdoor station, such as `door_call`, carry the entrance address, so set `address` to the entrance address for those. While the device address is not set, sensors without `address` match any address.
:::

## Locks
The `scs_bus_device` Lock platform represents the door of one outdoor station, so you can add a lock for every entrance. Unlocking sends the door opener telegram and the lock shows as locked again after `auto_lock`.

| Option              | Description                                   | Required | Default    |
|---------------------|-----------------------------------------------|----------|------------|
| `id`                | Unique ID for the lock component.             | | |
| `scs_bus_device_id` | ID of the related `scs_bus_device` instance.  | | |
| `address` | Address of the outdoor station this lock opens. Templatable. | ✅ | |
| `auto_lock`         | Time until the lock is shown as locked again. | | `5s` |
| `icon`              | Icon to represent the lock in the UI.         | | `mdi:door` |
| `before_unlock_action` | Defines actions to be triggered before the door opener is sent. | | |
| `after_unlock_action` | Defines actions to be triggered after the door opener is sent. | | |
| `lock_action` | Defines actions to be triggered when the lock state is changed back to locked. | | |

See [Open Door](#open-door) for the telegrams that are sent.

The lock also shows as unlocked when a door opener telegram is received from the bus, for example when you press the button of your indoor station: `open_door` to the address of the lock, or `open_door_during_call` with the address of the device during a session with that outdoor station.

## Actions
### Sending Telegrams <Badge type="tip" text="scs_bus_device.send" />
You can send telegrams on the bus using this action. The telegram carries the address of the device, so you only need the type.

::: tip NOTE
To send a raw telegram use the [`scs_bus.send`](./esphome-component-scs-bus#sending-telegrams) action of the base component.
:::

| Option    | Description                                                          | Required | Default |
|-----------|----------------------------------------------------------------------|----------|---------|
| `id`      | ID of the `scs_bus_device` instance.                                 | ✅ | |
| `type`    | [Telegram type](./esphome-component-scs-bus#telegram-types) to send. | ✅ | |
| `address` | Overrides the address of the device.                                 | | address of the device |
| `payload` | Overrides the default payload of the type.                           | | payload of the type |

::: code-group
```yaml [Telegram Builder]
on_...:
  - scs_bus_device.send:
      id: scs_bus_indoor_station
      type: start_talking
```

```yaml [Telegram Builder (address)]
on_...:
  - scs_bus_device.send:
      id: scs_bus_indoor_station
      type: video
      address: !lambda "return id(entrance_door_station_address).state;"
```

```yaml [Raw Telegram]
on_...:
  - scs_bus.send:
      telegram: 0xB3066088
```
:::

Nothing is sent and a warning is logged if neither `address` nor the address of the device is set.

### Open Door <Badge type="tip" text="scs_bus_device.open_door" />
Opens the door of the outdoor station with the given `address`.

- Idle: sends `open_door` followed by `open_door_release` to the address.
- During a session of the device with that outdoor station: sends `open_door_during_call` with the address of the device, as the original indoor stations do.

| Option    | Description                                    | Required |
|-----------|------------------------------------------------|----------|
| `id`      | ID of the `scs_bus_device` instance.           | ✅ |
| `address` | Address of the outdoor station. Templatable.   | ✅ |

```yaml
on_...:
  - scs_bus_device.open_door:
      id: scs_bus_indoor_station
      address: !lambda "return id(entrance_door_station_address).state;"
```

A warning is logged if the address is not set (`0xFFFF`).

## Door Station Addresses
The address of an outdoor station is not stored by the components. Keep it in a [template number](https://esphome.io/components/number/template/) and pass it to the binary sensors, locks and actions with a lambda, as shown in the example below. This way you can add a number, a doorbell and a lock for every door.

Addresses are the decimal value of the two address bytes of a telegram, for example `B0A06F88` → `0xA06F` = `41071`. Use `65535` for not set.

## Setup Mode
The component does not learn addresses on its own. The Doorman firmware ships the `bus_devices/interactive-setup.scs-bus.yaml` package, which adds a **Setup Mode** switch like the TC:BUS firmware:

1. Turning on the setup mode clears both addresses. It also turns on automatically at boot while an address is not set.
2. Ring at the entrance. The `door_call` telegram sets the **Entrance Station Address**.
3. The indoor station that is called answers with `session_start`. This sets the **Indoor Station Address** and completes the setup.

If no indoor station answers within 10 seconds, the setup mode ends and the indoor station address has to be entered manually.

## Example YAML Configuration
This is an example configuration for the component in ESPHome:

```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ scs_bus, scs_bus_device ]

scs_bus:
  id: scs_bus_id

scs_bus_device:
  - id: scs_bus_indoor_station
    type: indoor_station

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

  - platform: scs_bus_device
    scs_bus_device_id: scs_bus_indoor_station
    address:
      name: "Indoor Station Address"

lock:
  - platform: scs_bus_device
    scs_bus_device_id: scs_bus_indoor_station
    name: "Entrance Door"
    address: !lambda "return id(entrance_door_station_address).state;"

binary_sensor:
  - platform: scs_bus_device
    scs_bus_device_id: scs_bus_indoor_station
    name: "Entrance Doorbell"
    type: door_call
    address: !lambda "return id(entrance_door_station_address).state;"

  - platform: scs_bus_device
    scs_bus_device_id: scs_bus_indoor_station
    name: "Pick up phone"
    type: start_talking
    auto_off: 0.2s
```
