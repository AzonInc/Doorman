---
description: Complete documentation for the HomeKit Bridge ESPHome component, including setup, configuration, and usage details.
---

# HomeKit Bridge Component <Badge type="tip" text="homekit_bridge" />
The HomeKit Bridge component turns the device into an Apple HomeKit bridge. It starts the HomeKit Accessory Protocol (HAP) server, handles pairing and reports the pairing and connection state. The accessories of the bridge are added with the [HomeKit](./esphome-component-homekit) component.

It is based on [HomeKey-ESPHome](https://github.com/rednblkx/HAP-ESPHome) by [@rednblkx](https://github.com/rednblkx) and uses the [esp-homekit-sdk](https://github.com/espressif/esp-homekit-sdk).

::: tip NOTE
This component only works on the ESP32 with the ESP-IDF framework and needs a network connection.
:::

## Configuration
The `homekit_bridge` component offers the following configuration options:

| Option                       | Description                                                                                                  | Required | Default      |
|------------------------------|--------------------------------------------------------------------------------------------------------------|----------|--------------|
| `id`                         | Unique ID for the component.                                                                                 | | |
| `name`                       | Name of the bridge shown in the Home app.                                                                    | | |
| `model`                      | Model shown in the Home app.                                                                                 | | `ESP32 HAP` |
| `manufacturer`               | Manufacturer shown in the Home app.                                                                          | | `ESPHome` |
| `setup_code`                 | Pairing code in the format `XXX-XX-XXX`.                                                                     | | `159-35-728` |
| `setup_id`                   | Setup ID, four alphanumeric characters. Used for the pairing QR code.                                        | | `DMS3` |
| `port`                       | Port of the HAP server.                                                                                      | | `32042` |
| `task_stack_size`            | Stack size of the HAP task in bytes.                                                                         | | `4096` |
| `on_pairing_started`         | Actions to run when a controller starts pairing.                                                             | | |
| `on_pairing_aborted`         | Actions to run when pairing is aborted.                                                                      | | |
| `on_pairing_timeout`         | Actions to run when the pairing mode times out.                                                              | | |
| `on_pairing_completed`       | Actions to run when a controller is paired. Returns the controller ID as the string variable `x`.            | | |
| `on_identify`                | Actions to run when the bridge is asked to identify itself.                                                  | | |
| `on_controller_connected`    | Actions to run when a controller connects. Returns the controller ID as the string variable `x`.             | | |
| `on_controller_disconnected` | Actions to run when a controller disconnects. Returns the controller ID as the string variable `x`.          | | |

::: warning
Change the `setup_code` if you do not use the Doorman firmware. The Doorman HomeKit firmware uses `291-21-998`.
:::

## Buttons
The `homekit_bridge` Button platform offers the following configuration options:

| Option          | Description                                                                             | Required |
|-----------------|-----------------------------------------------------------------------------------------|----------|
| `hap_id`        | ID of the related `homekit_bridge` instance.                                            | |
| `factory_reset` | Button that removes all HomeKit pairings, so the bridge can be paired again.            | |

## Conditions
### Paired <Badge type="tip" text="homekit.paired" />
True if at least one controller is paired.

### Connected <Badge type="tip" text="homekit.connected" />
True if at least one controller is connected.

```yaml
on_...:
  - if:
      condition: homekit.paired
      then:
        - logger.log: "Paired, waiting for a connection"
  - wait_until:
      condition: homekit.connected
```

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ homekit_bridge ]

homekit_bridge:
  name: "Doorman"
  manufacturer: "AzonInc"
  model: "Doorman S3"
  setup_code: '291-21-998'
  setup_id: DMS3
  on_pairing_completed:
    - logger.log:
        format: "HomeKit paired successfully with: %s"
        args: [ 'x.c_str()' ]
  on_controller_connected:
    - logger.log:
        format: "HomeKit controller %s connected!"
        args: [ 'x.c_str()' ]

button:
  - platform: homekit_bridge
    factory_reset:
      name: "Reset HomeKit Pairing"
```
