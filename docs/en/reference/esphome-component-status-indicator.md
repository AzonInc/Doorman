---
description: Complete documentation for the Status Indicator ESPHome component, including setup, configuration, and usage details.
---

# Status Indicator Component <Badge type="tip" text="status_indicator" />
The Status Indicator component decides which device status is shown at any time and runs the matching automation, for example to set the color and effect of the RGB status LED. It watches the system states on its own (Wi-Fi, network, API, MQTT, warnings and errors) and lets you add your own states with a priority.

It is based on the status indicator by [@nielsnl68](https://github.com/nielsnl68).

## How does it work?
Only one status is active at a time. On every loop the component picks the status to show in this order:

1. **System states**, first match wins: app error, Wi-Fi access point, Improv, network, API, MQTT, app warning.
2. **Custom states** that were pushed with [`status.push`](#push-a-status). If several are pushed, the one with the highest `priority` is shown.
3. **`on_turn_off`**, if nothing else applies.

When the status changes, the running automation of the previous status is stopped and the automation of the new status is triggered once.

A system state is only considered if its trigger is configured. For example, without `on_network_disconnected` a lost network connection does not change the indicator.

## Configuration
The `status_indicator` component offers the following configuration options:

| Option                    | Description                                                                 | Required |
|---------------------------|-----------------------------------------------------------------------------|----------|
| `id`                      | Unique ID for the component.                                                | |
| `on_turn_off`             | Actions to run when no status applies, usually turning the LED off.         | ✅ |
| `on_app_error`            | Actions to run while the application reports an error.                      | |
| `on_clear_app_error`      | Actions to run when the error is cleared.                                   | |
| `on_app_warning`          | Actions to run while the application reports a warning.                     | |
| `on_clear_app_warning`    | Actions to run when the warning is cleared.                                 | |
| `on_wifi_ap_enabled`      | Actions to run while the Wi-Fi access point is active.                      | |
| `on_wifi_ap_disabled`     | Actions to run when the Wi-Fi access point is turned off.                   | |
| `on_improv_enabled`       | Actions to run while Improv (BLE) is active.                                | |
| `on_improv_disabled`      | Actions to run when Improv is no longer active.                             | |
| `on_network_disconnected` | Actions to run while the network is not connected.                          | |
| `on_network_connected`    | Actions to run when the network is connected again.                         | |
| `on_api_disconnected`     | Actions to run while no API client is connected.                            | |
| `on_api_connected`        | Actions to run when an API client is connected.                             | |
| `on_mqtt_disconnected`    | Actions to run while the MQTT client is not connected.                      | |
| `on_mqtt_connected`       | Actions to run when the MQTT client is connected.                           | |
| `on_custom_status`        | List of [custom states](#custom-states).                                    | |

## Custom States
Each entry of `on_custom_status` defines a status that you turn on and off yourself:

| Option       | Description                                                                             | Required | Default |
|--------------|-----------------------------------------------------------------------------------------|----------|---------|
| `trigger_id` | ID of the status, used by `status.push` and `status.pop`.                               | ✅ | |
| `priority`   | `0`–`9999`. If several states are pushed, the highest priority is shown.                | | `0` |
| `group`      | Name of a group. Pushing a status removes all other pushed states of the same group.    | | |
| `then`       | Actions to run when the status becomes the active one.                                  | ✅ | |

Groups are useful for states that replace each other, such as the steps of a setup process.

## Actions
### Push a Status <Badge type="tip" text="status.push" />
Turns a custom status on. Other pushed states of the same group are removed.

```yaml
on_...:
  - status.push: setup_mode_complete
```

### Pop a Status <Badge type="tip" text="status.pop" />
Turns a custom status off, either a single one by its `trigger_id` or all states of a `group`.

```yaml
on_...:
  - status.pop: setup_mode_complete

  - status.pop:
      group: setup_mode
```

## Example YAML Configuration
```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ status_indicator ]

status_indicator:
  on_turn_off:
    then:
      - light.turn_off:
          id: doorman_rgb_status_led
          transition_length: 1s
  on_wifi_ap_enabled:
    then:
      - light.turn_on:
          id: doorman_rgb_status_led
          effect: pulse
  on_custom_status:
    - trigger_id: ring_to_open_active
      priority: 100
      then:
        - light.turn_on:
            id: doorman_rgb_status_led
            red: 100%
            green: 100%
            blue: 0%

    - trigger_id: setup_mode_complete
      priority: 300
      group: setup_mode
      then:
        - light.turn_on:
            id: doorman_rgb_status_led
            red: 0%
            green: 100%
            blue: 10%

switch:
  - platform: template
    name: "Ring To Open"
    optimistic: true
    on_turn_on:
      - status.push: ring_to_open_active
    on_turn_off:
      - status.pop: ring_to_open_active
```
