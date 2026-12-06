---
description: Complete documentation for the HomeKit ESPHome component, including setup, configuration, and usage details.
---

# HomeKit Component <Badge type="tip" text="homekit" />
The HomeKit component exposes existing ESPHome entities as accessories of the [HomeKit Bridge](./esphome-component-homekit-bridge). You list the entities by their ID, grouped by type. Changes are synchronized in both directions: the Home app controls the entity, and state changes of the entity are reported to HomeKit.

It is based on [HomeKey-ESPHome](https://github.com/rednblkx/HAP-ESPHome) by [@rednblkx](https://github.com/rednblkx).

::: tip NOTE
The `homekit_bridge` component is loaded automatically, but you still have to configure it to set the name and the setup code.
:::

## Configuration
The `homekit` component offers the following configuration options. Every option takes a list of entities.

| Option          | HomeKit accessory                                                                        |
|-----------------|------------------------------------------------------------------------------------------|
| `doorbell`      | Doorbell from an [event](https://esphome.io/components/event/) entity, optionally with a linked lock. |
| `lock`          | Lock mechanism from a lock entity.                                                       |
| `light`         | Light bulb from a light entity.                                                          |
| `switch`        | Switch from a switch entity.                                                             |
| `button`        | Switch from a button entity. Turning it on presses the button.                           |
| `event`         | Stateless programmable switch from an event entity.                                      |
| `binary_sensor` | Sensor from a binary sensor entity. The type depends on the [device class](#binary-sensors). |
| `sensor`        | Sensor from a sensor entity. The type depends on the [device class](#sensors).           |
| `fan`           | Fan from a fan entity.                                                                   |
| `climate`       | Thermostat from a climate entity.                                                        |

Other options:

| Option              | Description                                    | Required |
|---------------------|------------------------------------------------|----------|
| `id`                | Unique ID for the component.                   | |
| `homekit_bridge_id` | ID of the related `homekit_bridge` instance.   | |

### Entity Options
Every entity entry offers the following options:

| Option        | Description                                                                               | Required | Applies to |
|---------------|-------------------------------------------------------------------------------------------|----------|------------|
| `id`          | ID of the ESPHome entity.                                                                 | ✅ | all |
| `on_identify` | Actions to run when the accessory is asked to identify itself in the Home app.            | | all |
| `lock_id`     | ID of a lock entity that is linked to the doorbell and shown with it in the Home app.     | | `doorbell` |
| `temp_units`  | Unit of a temperature sensor: `CELSIUS` or `FAHRENHEIT`.                                  | | `sensor` (default `CELSIUS`) |

## Doorbells and Events
`doorbell` and `event` entries translate the event types of the ESPHome event entity into HomeKit button presses:

| Event type | HomeKit       |
|------------|---------------|
| `single`   | Single press  |
| `double`   | Double press  |
| `long`     | Long press    |

Any other event type is reported as a long press.

## Binary Sensors
The HomeKit sensor type is selected by the device class of the binary sensor:

| Device class       | HomeKit sensor |
|--------------------|----------------|
| `motion`           | Motion sensor |
| `occupancy`        | Occupancy sensor |
| `moisture`         | Leak sensor |
| `smoke`            | Smoke sensor |
| `carbon_monoxide`  | Carbon monoxide sensor |
| `door`, `window`, none or any other | Contact sensor |

## Sensors
The HomeKit sensor type is selected by the device class of the sensor:

| Device class      | HomeKit sensor |
|-------------------|----------------|
| `temperature` or none | Temperature sensor |
| `humidity`        | Humidity sensor |
| `illuminance`     | Light sensor |
| `aqi`, `pm10`, `pm25` | Air quality sensor |
| `carbon_dioxide`  | Carbon dioxide sensor |
| `carbon_monoxide` | Carbon monoxide sensor |

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ homekit_bridge, homekit ]

homekit_bridge:
  name: "Doorman"
  setup_code: '291-21-998'

homekit:
  doorbell:
    - id: entrance_doorbell_pattern
      lock_id: entrance_door
      on_identify:
        - logger.log: "Identify entrance doorbell"

  light:
    - id: hallway_light

  switch:
    - id: doorman_relay

  binary_sensor:
    - id: door_contact
```
