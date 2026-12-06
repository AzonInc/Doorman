---
description: Complete documentation for the Siedle In-Home Bus Device ESPHome component, including setup, configuration, and usage details.
---

# SIEDLE:IN-HOME-BUS Device Component <Badge type="tip" text="siedle_in_home_bus_device" /> <Badge type="warning" text="Experimental" />
This component extends the [SIEDLE:IN-HOME-BUS](./esphome-component-siedle-in-home-bus) base component and represents a single device on the bus, usually the indoor station of your apartment. It stores the address of the device and uses it to match received telegrams and to send telegrams in its name.

## Configuration
The `siedle_in_home_bus_device` component offers the following configuration options:

| Option                  | Description                                       | Required | Default          |
|-------------------------|---------------------------------------------------|----------|------------------|
| `id`                    | Unique ID for the component.                      | ✅ | |
| `siedle_in_home_bus_id` | ID of the related `siedle_in_home_bus` instance.  | | |
| `type`                  | Device type. Available options: `indoor_station`. | | `indoor_station` |
| `bus`                   | Bus (line) the device is connected to.            | | `0x08` |

## Number Inputs
The `siedle_in_home_bus_device` Number Input platform offers the following configuration options:

| Option                         | Description                                             | Required | Default |
|--------------------------------|---------------------------------------------------------|----------|---------|
| `siedle_in_home_bus_device_id` | ID of the related `siedle_in_home_bus_device` instance. | | |
| `address`                      | Address Number Input to set the address of the device.  | | `255` (not set) |

Addresses are `0`–`31`. The value is stored in flash.

::: tip
The Doorman firmware learns the address with the setup mode, like with TC:BUS: turn it on and ring at the entrance.
:::

## Binary Sensors
The `siedle_in_home_bus_device` Binary Sensor turns on when a telegram of the given type is sent to or by the device and turns off again after `auto_off`.

| Option                         | Description                                                                                                    | Required | Default        |
|--------------------------------|----------------------------------------------------------------------------------------------------------------|----------|----------------|
| `id`                           | Unique ID for the binary sensor component.                                                                     | ✅ | |
| `siedle_in_home_bus_device_id` | ID of the related `siedle_in_home_bus_device` instance.                                                        | | |
| `type`                         | [Telegram type](./esphome-component-siedle-in-home-bus#telegram-types) that triggers the binary sensor.          | ✅ | |
| `address`                      | Address of the other device of the telegram, e.g. the door station. Not set or `0xFF` matches any. Templatable. | | any |
| `auto_off`                     | Time period after which the sensor automatically turns off.                                                    | | `3s` |
| `icon`                         | Icon to represent the sensor in the UI.                                                                        | | `mdi:doorbell` |
| `name`                         | Name of the binary sensor.                                                                                     | | `Doorbell` |

While the device address is not set, telegrams of all devices match.

## Locks
The `siedle_in_home_bus_device` Lock platform represents the door of one door station, so you can add a lock for every entrance. Unlocking sends `open_door` from the device to the `address` of the lock, and the lock shows as locked again after `auto_lock`.

| Option                         | Description                                             | Required | Default    |
|--------------------------------|---------------------------------------------------------|----------|------------|
| `id`                           | Unique ID for the lock component.                       | | |
| `siedle_in_home_bus_device_id` | ID of the related `siedle_in_home_bus_device` instance. | | |
| `address`                      | Address of the door station this lock opens. Templatable. | ✅ | |
| `auto_lock`                    | Time until the lock is shown as locked again.           | | `5s` |
| `icon`                         | Icon to represent the lock in the UI.                   | | `mdi:door` |
| `before_unlock_action` | Defines actions to be triggered before the door opener is sent. | | |
| `after_unlock_action` | Defines actions to be triggered after the door opener is sent. | | |
| `lock_action` | Defines actions to be triggered when the lock state is changed back to locked. | | |

The lock also shows as unlocked when an `open_door` telegram from the device to the address of the lock is received from the bus, for example when you press the button of your indoor station.

## Actions
### Sending Telegrams <Badge type="tip" text="siedle_in_home_bus_device.send" />
You can send telegrams on the bus using this action. The device is the source of the telegram, so you only need the type and the destination.

::: tip NOTE
To send a raw telegram use the [`siedle_in_home_bus.send`](./esphome-component-siedle-in-home-bus#sending-telegrams) action of the base component.
:::

| Option            | Description                                                                     | Required | Default |
|-------------------|---------------------------------------------------------------------------------|----------|---------|
| `id`              | ID of the `siedle_in_home_bus_device` instance.                                 | ✅ | |
| `type`            | [Telegram type](./esphome-component-siedle-in-home-bus#telegram-types) to send. | ✅ | |
| `destination`     | Destination address.                                                            | ✅ | |
| `destination_bus` | Destination bus.                                                                | | bus of the device |

::: code-group
```yaml [Telegram Builder]
on_...:
  - siedle_in_home_bus_device.send:
      id: siedle_in_home_bus_indoor_station
      type: light
      destination: 0x00
```

```yaml [Telegram Builder (other bus)]
on_...:
  - siedle_in_home_bus_device.send:
      id: siedle_in_home_bus_indoor_station
      type: callback
      destination: !lambda "return id(entrance_door_station_address).state;"
      destination_bus: 0x09
```

```yaml [Raw Telegram]
on_...:
  - siedle_in_home_bus.send:
      telegram: 0x56021120
```
:::

Nothing is sent and a warning is logged if the address of the device is not set.

### Open Door <Badge type="tip" text="siedle_in_home_bus_device.open_door" />
Sends `open_door` from the device to the door station with the given `address`.

| Option    | Description                                         | Required |
|-----------|-----------------------------------------------------|----------|
| `id`      | ID of the `siedle_in_home_bus_device` instance.     | ✅ |
| `address` | Address of the door station. Templatable.           | ✅ |

```yaml
on_...:
  - siedle_in_home_bus_device.open_door:
      id: siedle_in_home_bus_indoor_station
      address: !lambda "return id(entrance_door_station_address).state;"
```

A warning is logged if the address (`0xFF`) or the address of the device is not set.

## Door Station Addresses
The address of a door station is not stored by the components. Keep it in a [template number](https://esphome.io/components/number/template/) and pass it to the binary sensors, locks and actions with a lambda, as shown in the example below. This way you can add a number, a doorbell and a lock for every door.

Addresses are `0`–`31`. Use `255` for not set.

## Setup Mode
The component does not learn addresses on its own. The Doorman firmware ships the `bus_devices/interactive-setup.siedle-in-home-bus.yaml` package, which adds a **Setup Mode** switch like the TC:BUS firmware:

1. Turning on the setup mode clears both addresses. It also turns on automatically at boot while an address is not set.
2. Ring at the entrance. The `door_call` telegram is sent by the door station to your indoor station, so its source sets the **Entrance Station Address** and its destination sets the **Indoor Station Address**.

## Example YAML Configuration
This is an example configuration for the component in ESPHome:

```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ siedle_in_home_bus, siedle_in_home_bus_device ]

siedle_in_home_bus:
  id: siedle_in_home_bus_id
  carrier_pin: GPIO9
  load_pin: GPIO5
  rx_pin:
    number: GPIO11
    inverted: true
  tx_pin: GPIO6

siedle_in_home_bus_device:
  - id: siedle_in_home_bus_indoor_station
    type: indoor_station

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

  - platform: siedle_in_home_bus_device
    siedle_in_home_bus_device_id: siedle_in_home_bus_indoor_station
    address:
      name: "Indoor Station Address"

lock:
  - platform: siedle_in_home_bus_device
    siedle_in_home_bus_device_id: siedle_in_home_bus_indoor_station
    name: "Entrance Door"
    address: !lambda "return id(entrance_door_station_address).state;"

binary_sensor:
  - platform: siedle_in_home_bus_device
    siedle_in_home_bus_device_id: siedle_in_home_bus_indoor_station
    name: "Entrance Doorbell"
    type: door_call
    address: !lambda "return id(entrance_door_station_address).state;"
```
