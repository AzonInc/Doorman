---
description: Stay up to date with Doorman's latest features, improvements, and important changes. Check the changelog and breaking changes to keep your system running smoothly.
---

# Release Notes & Changelog
Welcome to the latest updates! Here's a breakdown of all the **new features**, **improvements**, and important **changes** you need to know. Be sure to check out the **Breaking Changes** section for any actions needed to keep everything running smoothly.

## 2026.12.1 <Badge type="warning" text="Next" />
### 🚨 IMPORTANT
Please carefully review the breaking changes listed below before updating!  
This release **will impact your current setup** and **requires** you to go through the **setup process again**.

### 🚀 What's New?
- **Virtual Bus Devices**  
   The `tc_bus_device` component can now create virtual bus devices that can be used in the same way as physical bus devices. For example, you can create an indoor or outdoor station which can react to calls but also call other devices.

- **SCS:BUS Support (experimental)**  
   The new [`scs_bus`](../reference/esphome-component-scs-bus) and [`scs_bus_device`](../reference/esphome-component-scs-bus-device) components receive and send telegrams on the SCS bus used by BTicino, Legrand and Tegui door entry systems. They need core board revision 2.3.x or newer. The entrance and indoor station addresses are set at runtime, either by hand or with the setup mode: turn it on and ring at the entrance. A second entrance is supported like with TC:BUS. Ready-to-use configurations for Home Assistant, MQTT, HomeKit and custom setups are available as `firmware/configurations/doorman-s3-rev2.scs-bus.<integration>.standard.master.yaml`. Doorbell pattern events, pre-open telegrams and Ring To Open for both entrances work like with TC:BUS. The firmware can be installed with the [web installer](../guide/firmware/installation), which now asks for the bus system, and receives OTA updates. It has not been tested on real hardware yet.

- **SIEDLE:IN-HOME-BUS Indoor Station (experimental)**  
   The [`siedle_in_home_bus`](../reference/esphome-component-siedle-in-home-bus) component now knows named telegram types, and the new [`siedle_in_home_bus_device`](../reference/esphome-component-siedle-in-home-bus-device) component holds the address of your indoor station. The entrance and indoor station addresses are set at runtime, either by hand or with the setup mode: turn it on and ring at the entrance. A second entrance is supported like with TC:BUS. Ready-to-use configurations for Home Assistant, MQTT, HomeKit and custom setups are available as `firmware/configurations/doorman-s3-rev2.siedle-in-home-bus.<integration>.standard.master.yaml`. Doorbell pattern events, pre-open telegrams and Ring To Open for both entrances work like with TC:BUS. The firmware can be installed with the [web installer](../guide/firmware/installation), which now asks for the bus system, and receives OTA updates.

- **SIEDLE:6+n Support (experimental)**  
   The `siedle_1n` component got a `hold_time` option for the 12 V AC call of older Siedle 6+n systems (e.g. HT 511 or HT 611), and the [web installer](../guide/firmware/installation) offers a `SIEDLE:6+n` firmware that uses the 1+n packages with matching thresholds. See the [component documentation](../reference/esphome-component-siedle-1n#siedle-6-n).

- **SIEDLE:1+n Support (experimental)**
   The new [`siedle_1n`](../reference/esphome-component-siedle-1n) component detects door calls of Siedle 1+n systems (e.g. HTS 711 or HTS 811) with the call line detection on GPIO9, as 1+n is not a bus and carries no data. The storey call is detected with the `ET` terminal, and the door is opened with the relay, connected to the door release contact `c` / `Tö`. Doorbell pattern events and Ring To Open are available. Ready-to-use configurations are available as `firmware/configurations/doorman-s3-rev2.siedle-1n.<integration>.standard.master.yaml`, and the [web installer](../guide/firmware/installation) offers the firmware next to the bus systems. It has not been tested on real hardware yet.

- **Firmware for Doorman FFI**
   The [Doorman FFI](../reference/smart-slot) gets its own firmware: Wi-Fi, updates, status LED and the connection to Home Assistant, MQTT or the standalone web interface. It is also available as Nuki Bridge firmware, uses the 2 MB PSRAM of the module and has no bus and intercom functions yet. You can pick it in the [web installer](../guide/firmware/installation) and the [firmware build service](../guide/firmware/build-service).

- **Nuki Bridge for all systems**
   The Nuki Bridge firmware is now also available for SCS:BUS, SIEDLE:IN-HOME-BUS and SIEDLE:1+n. Ring To Open for the apartment door needs an apartment doorbell and is therefore offered with TC:BUS and SIEDLE:1+n only.

### ✨ Improvements
- **Audio Extension: Bus Audio Switch**  
   The audio firmware controls the IO expander of the audio extension (revision 2.3.0 and newer) with the new `Bus Audio` switch. The bus audio circuit is switched on while something is played or the microphone records, and off again when both are idle.

- **Audio Extension: Full Duplex**  
   The audio firmware uses the full duplex mode of the ESPHome `i2s_audio` component, so speaker and microphone share one I²S bus. The microphone is set up but not used yet.

- **Refactored Status LED Logic**  
   The RGB Status LED now properly works as expected when transitioning between multiple states ans respects several toggles.

- **Protocol Decoder Rewrite**  
   After rewriting the protocol decoder, the bus protocol is now implemented more accurately, enabling both the transmission of acknowledge telegrams and their correct detection.

- **More Device Settings**  
   The `tc_bus_device` component now provides additional options for creating entities for specific device settings. These were introduced for the new virtual devices but will also enhance support for physical devices.

- **Restore RTO Timeout**  
   An active [Ring To Open](https://doorman.azon.ai/guide/features/ring-to-open) timeout is now preserved across restarts. Previously, the timeout was temporary and reset whenever the system restarted.

- **Read Memory Retry Logic**  
   If a device does not respond during memory reads, the request is now retried up to two times per block. If it still fails, the operation times out instead of blocking subsequent read operations.

- **Support multi-block memory writes**  
   The component now allows writing data larger than 8 bits by using multiple write commands, supporting sizes of up to 32 bits.

- **Telegram Builder extension**  
   The telegram builder now supports building `found_device`, `initialize_door_station`, `end_of_ringtone`, `end_of_door_readiness`, `door_closed`, `door_opened` telegrams.

- **Door readiness tracking**  
   The `tc_bus` component now keeps track of the current door readiness state. You can access the state with `is_door_readiness_active()`. There is also a new Door Readiness Binary Sensor available.

- **send_telegram() return value**  
   Every `send_telegram()` function now returns the sent telegram as `TelegramData`. This will be the actual sent telegram after any modifications by the telegram builder.

- **TC:BUS Serial**  
   The [tc_bus_serial](https://doorman.azon.ai/reference/esphome-component-serial) component can be compiled again, ignores malformed telegrams and no longer blocks while no computer is connected. A dedicated UART can be used with `uart_id`.

- **Web Interface**  
   The Restart, Safe mode and Restore Factory Settings buttons ask for confirmation, and a progress dialog waits until Doorman is back online and then reloads the page. The log console got a button to clear the log, the page stays scrollable behind the open console, and the translucent bars stay readable in Firefox when it does not render the blur. The Uptime sensor is shown as date and time when it is a timestamp and as whole seconds otherwise.

### 🚨 Breaking Changes
- **Restructured firmware packages**  
   The firmware packages are now split into a bus independent part and a bus specific part, so `TC:BUS`, `SCS:BUS` and `SIEDLE:IN-HOME-BUS` are built the same way. If your YAML configuration still lists the old packages, it will no longer work as before:

   | Old package | New packages |
   | :----- | :----- |
   | `common/base.yaml` | `base/system.yaml` and `base/tc-bus.yaml` |
   | `common/relay.yaml` | `common/relay.yaml` and `common/relay.tc-bus.yaml` |
   | `api/homeassistant.yaml` | `api/homeassistant.yaml` and `api/homeassistant.tc-bus.yaml` |
   | `api/mqtt.yaml` | `api/mqtt.yaml` and `api/mqtt.tc-bus.yaml` |
   | `api/homekit.yaml` | `api/homekit.yaml` and `api/homekit.tc-bus.yaml` |
   | `bus_devices/interactive-setup.yaml` | `bus_devices/interactive-setup.tc-bus.yaml` |
   | `pattern_events/pattern-events.yaml` | `pattern_events/pattern-events.yaml` and `pattern_events/pattern-events.tc-bus.yaml` |
   | `ring_to_open/ring-to-open.yaml` | `ring_to_open/ring-to-open.yaml` and `ring_to_open/ring-to-open.tc-bus.yaml` |
   | `debug/debug-utilities.yaml` | `debug/debug-utilities.yaml` and `debug/debug-utilities.tc-bus.yaml` |

   `common/base.yaml` and `bus_devices/interactive-setup.yaml` no longer exist, so the build fails. The other packages still exist but only contain the bus independent part. Without the new `tc-bus` packages, the door opener relay modes (only `Standalone` is left), the `send_tc_telegram` actions and MQTT topics, the `esphome.doorman` event, the HomeKit accessories, the apartment doorbell patterns and the `Function Button` and `External Button` triggers of Ring To Open are missing without any error.  
   The apartment door of Ring To Open is now part of `ring_to_open/ring-to-open-nuki.yaml`, so its `Apartment` options are only offered by the Nuki Bridge firmware.  
   Please replace the `packages` section of your configuration with the one from the current [board configuration files](https://doorman.azon.ai/guide/firmware/installation#board-configuration-files).

- **Renamed pin substitutions**  
   The substitutions `rx_pin` and `tx_pin` have been renamed to `tc_rx_pin` and `tc_tx_pin`. If you override them in your configuration, rename them there as well. The old names are ignored and the default pins are used.

- **TC:BUS Serial and Improv**  
   The `tc_bus_serial` component can no longer be combined with `improv_serial` on the logger port, because both would read from it. Remove `improv_serial` or set a `uart_id`.

- **Interrupt based protocol Decoding**  
   Following the introduction of RMT-backed protocol decoding in 2026.1.0, the system has reverted to interrupt-based decoding.  
   This allows precise, real-time responses to protocol events and removes the need for `remote_transmitter` and `remote_receiver`. Instead, `rx_pin` and `tx_pin` will now be used.

- **Renamed keys**  
   The `force_long_door_opener_protocol` key has been renamed to `use_long_door_opener_protocol`.

- **Renamed telegram types**  
   The `ack` telegram type has been renamed to `ack_status` and the `data` telegram type has been renamed to `ack_data`.

- **ESPHome 2026.11.0 required**  
   The minimum required ESPHome version has been updated to **2026.11.0**. Sub-devices now define a `relation` (`via` or `child`), which ESPHome uses to describe how they relate to Doorman.

- **Nuki Bridge: ESPHome BLE stack**  
   The [ESPHome_nuki_lock](https://github.com/uriyacovy/ESPHome_nuki_lock) component now uses ESPHome's own BLE stack (`esp32_ble_tracker`) instead of NimBLE. Existing pairings are migrated automatically. The `pairing_enabled` switch has been renamed to `bluetooth_pairing_enabled` and the default `ble_command_timeout` is now `10s`.

- **Doorbell event type `single` renamed to `ring`**  
   Home Assistant expects doorbell event entities to fire a `ring` event. The single press event type of the Entrance, Second Entrance and Apartment Doorbell [pattern events](https://doorman.azon.ai/guide/features/pattern-events) has therefore been renamed from `single` to `ring`. Please update your automations that trigger on `single` and re-import the [blueprints](https://doorman.azon.ai/guide/firmware/home-assistant#blueprint-collection). The Phone pick up pattern still uses `single`.


## 2026.1.1 <Badge type="tip" text="Stable" />

### ✨ Improvements
- **Adjust Telegram start timing**  
   The Telegram start sequence timing has been slightly modified to address edge cases where decoding failed.

## 2026.1.0
### 🚨 IMPORTANT
Please carefully review the breaking changes listed below before updating!  
This release **will impact your current setup** and **requires** you to go through the **setup process again**.

### 🚀 What's New?
- **Streamlined Door Control with Unified Lock Entities**  
   The `Open Door` buttons have been replaced by new, standardized lock entities.  
   You can now use the `lock.unlock` action in Home Assistant for seamless door control.  
   This change simplifies dashboard integration and delivers a more consistent, intuitive experience.

- **Use Light Entity instead of Button for Hallway Light**  
   The `Turn on the light` button has been replaced by the `Hallway Light` light entity.  
   You can now use the `light.turn_on` action in Home Assistant to turn on the hallway light. This change simplifies dashboard integration and delivers a more consistent, intuitive experience.

- **Extended Ring to Open to Apartment Doorbells**  
   [Ring To Open](https://doorman.azon.ai/guide/features/ring-to-open) now also works with your apartment doorbell when paired with a Nuki Smart Lock — making access even more convenient and seamless.

- **MQTT Integration**  
   The configuration assistant now allows you to select the [MQTT integration](https://doorman.azon.ai/guide/firmware/mqtt).  
   After flashing, just enter your broker credentials via the built-in web interface.

- **HomeKit Integration**  
   To enable native control through Apple's Home app and Siri, you can now choose the [HomeKit integration](https://doorman.azon.ai/guide/firmware/homekit) in the configuration assistant.

- **Pre-Open Telegrams**  
   In some setups, it's necessary to send one or more preparatory telegrams to select the correct door. This feature allows you to define and send a sequence of telegrams before the `open_door` telegram is executed.

- **Relay Mode**  
   It is now possible to activate the integrated relay when opening the entrance doors.  
   This can be configured using the `Relay Mode` setting.

- **Show Bus Activity via Status LED**  
   Added a new switch that, when enabled, makes the status LED blink briefly to indicate bus activity. Helpful for debugging and verifying communication with the door system. Disabled by default.

- **Subdevices**  
   By using sub-devices, entities can now be grouped and organized more logically in Home Assistant.

### ✨ Improvements
- **Refined Configuration for Ring to Open**  
   The configuration options have been separated per door, giving you greater flexibility to customize the [Ring To Open](https://doorman.azon.ai/guide/features/ring-to-open) behavior according to your specific requirements.

   Additionally, the Delay settings are now presented as dropdown menus, making it more intuitive to use the random delay feature—which was previously hidden behind the 60-second setting.

- **Smarter Ring to Open with Pattern Recognition**  
   The door now opens only when a configured doorbell ring pattern is detected, offering more precise control over access.

- **Quadruple Doorbell Pattern**  
   A new quadruple-press pattern has been added, with slightly refined timing to improve reliability and avoid overlap with other patterns.

- **Wi-Fi Signal Sensor**  
   The default firmware now includes a Wi-Fi signal strength sensor, which was previously only available in the developer version.

- **Component split**  
   The `tc_bus` ESPHome component has been refactored into three separate components: `tc_bus`, `tc_bus_device`, and `doorman_hardware`. This change improves maintainability and adds flexibility when working with multiple TC:BUS devices.

- **TC:BUS Serial Component**  
   The `tc_bus_serial` ESPHome component is now available, enabling serial communication with the TC:BUS via USB.

- **Extended Model Detection Support**  
   Detection capabilities now include additional older models like the `TTC-xx` and `TTS-xx` and common outdoor stations.

- **Fixed TASTA settings**  
   The ringtone settings for TASTA indoor stations now work as expected.

- **Expanded Support for Model-Specific Settings**  
   Settings compatibility has been added for most indoor station models and also for some outdoor station models.

- **Enhanced Reliability with Remote Peripheral**  
   Data reading is now based on RMT, providing more reliability compared to the previous interrupt-based method.

- **Telegram Queue**  
   Outgoing telegrams are now queued to prevent data loss.

- **Outdoor Station Button Configuration**  
   Added methods to read and write the doorbell button configuration of the outdoor station.

- **Added Support for next gen Nuki smart locks**  
   Nuki Smart Locks Ultra / Go / 5th gen are now supported by the Nuki component.

### 📝 Other Updates
- **Firmware Configuration Assistant**  
   The new assistant makes flashing the firmware easier than ever — not much technical experience required.

- **Telegram Binary Sensors Disabled by Default**  
   Since event entities offer the most convenient way to work with the doorbell, binary sensors are now disabled by default when adding Doorman to Home Assistant. You can still enable them manually at any time if needed.

- **Enhanced Captive Portal UX**  
   Building upon the ESPHome foundation, Doorman now features a custom-branded captive portal, offering a more consistent UX for Wi-Fi configuration.

- **More Readable Log Messages**  
   Log messages have been refined for improved clarity and readability.

### 🚨 Breaking Changes
- **Renamed `command` to `telegram`**  
   The `command` terminology has been replaced with `telegram`. If you're using the `tc_bus.send` action, you must update your configuration accordingly.  
   Additionally, the `CommandData` class has been renamed to `TelegramData`.  
   For full migration details, please refer to the updated ESPHome component documentation.

- **Adjusted Services**  
   We've made changes to the Home Assistant services to make them easier to use:
   - **Old Format**:
     ```yaml
     service: esphome.doorman_s3_send_tc_telegram_raw
     data:
       telegram: 0x1C30BA41
     ```
   - **New Format**:
     ```yaml
     service: esphome.doorman_s3_send_tc_telegram_raw
     data:
       telegram: "1C30BA41"
     ```
     **Why it's awesome**: The raw commands are now string based which is easier to use in automations.

- **Transition to RMT Components**  
   The `TC:BUS` component no longer supports the `rx_pin` and `tx_pin` options.  
   Instead, you must now define the `remote_receiver` and `remote_transmitter` components when using your own custom config.

- **Home Assistant Events Removed from Component**  
   Events are no longer directly handled by the `tc_bus` component. Instead, they are now defined in the Home Assistant–specific Doorman configuration YAML file.

- **Removed Open Door and Light Buttons**  
   The `Turn on the light` and `Open Door` buttons have been removed in favor of more efficient control methods.

- **Renamed Ring to Open Entities**  
   The [Ring To Open](https://doorman.azon.ai/guide/features/ring-to-open) entities are now labeled as `RTO: Door Name – Setting` to reflect the updated configuration structure, improving clarity and consistency.

- **Renamed Intercom Model Entity**  
   The `Intercom Model` setting has been renamed to `Indoor Station Model` for more consistency with the documentation and to better reflect its purpose.

- **Renamed Nuki Lock**  
   The `Nuki Lock` entity has been renamed to `Apartment Door` for better alignment with the naming convention used for other doors.

- **Changed Setup Mode logic**  
   Previously, setup mode saved the outdoor station address only once, when pressing either the apartment doorbell or the outdoor station doorbell. This caused issues if the system was using a non-default address.  
   Now, you need to press the outdoor station doorbell for each door to ensure the address is saved correctly. Take a look [here](https://doorman.azon.ai/guide/getting-started#interactive-setup) for more information.

- **Model List Reordered**  
   The order of models has been updated. Your previously selected model may have changed, so you might need to reselect and set it up again.

- **Minimum ESPHome Version Set**  
   The minimum required version has been updated to **2026.1.0**.

## 2025.3.0
### ✨ Improvements
- **Fix Update Process**  
   Firmware updates are now correctly identified and retrieved for each specific firmware variant.

- **Ring to Open Toggle Trigger**  
   You can now choose which trigger will toggle the Ring To Open automation as some models use the button for specific purposes.

- **Expanded Support for Model Detection**  
   Now, models without configuration settings are also detected.
   
- **Setup mode delays**  
   By introducing some delay, we allow the ringtone to finish on setup mode.

### 📝 Other Updates
- **Nuki Component**  
   The [ESPHome_nuki_lock](https://github.com/uriyacovy/ESPHome_nuki_lock) component now runs on IDF, removing the need for the Arduino framework.

- **Configuration YAML Files Restructured**  
   The configuration files have been reorganized to enhance modularity and enable support for additional host platforms.

- **Precompiled binaries for ESP32-S3, ESP32**  
   The Doorman ESPHome firmware is available for these platforms.

### 🚨 Breaking Changes
- **Ring to Open Toggle Trigger**  
   The new option is set to `Manual` by default. You'll need to set it to `Function Button` to restore the previous behavior.

- **Minimum ESPHome Version Set**  
   We've bumped the minimum required version to **2025.2.0**.

## 2025.2.0
### 🚀 What's New?
- **Added a Switch to turn off the Status LED while Ring to Open is active**  
   If you don't want the Status LED to blink while Ring to Open is active, you can now easily turn it off.

- **Automatic Model Detection**  
   The setup mode now attempts to automatically identify the indoor station model. However, this process is not compatible with all models, as some do not support automatic detection.

- **Introduced a button to identify your indoor station model**  
   You can now effortlessly determine the correct model for your settings by simply pressing the "Identify" button, perfect for cases where you're unsure which model you own.

- **Expand Support for Model Settings**  
   Implemented settings compatibility for TCS TASTA (Koch TC60) IVW5xxx and ISW5xxx models.

### ✨ Improvements
- **Fix Parser Telegram Length**  
   Previously, the telegram length was not properly parsed, which occasionally led to 32-bit telegrams being misinterpreted. This issue has now been resolved.
   
- **Configure Entrance Outdoor Station ID**  
   It is now feasible to replace the entrance outdoor station in the exceptional instances where non-default addresses are utilized. The setup mode will also set the entrance outdoor station address.

- **Automatically Disable BLE Server When Not Needed**  
   The BLE Server is now automatically disabled once Wi-Fi is connected. Note: This behavior applies exclusively to the Standard Firmware.

- **Fixed Memory Reading for Some Intercom Models**  
   The memory will now be correctly read from your indoor station.

- **Automatic Intercom Memory Reading**  
   The intercom memory is now automatically read during boot and after model identification. Manual memory readings are still possible but no longer necessary.

- **Experimental Update Switch**   
   Instead of having two separate update entities, there's now a single one that checks for updates based on a new switch. This switch lets you easily toggle experimental updates from the dev branch on or off.

### 📝 Other Updates
- **Nuki Component**  
   The [ESPHome_nuki_lock](https://github.com/uriyacovy/ESPHome_nuki_lock) component now leverages Doorman S3's PSRAM, potentially enhancing the overall performance.

### 🚨 Breaking Changes
- **PSRAM Compatibility**  
   Some users, particularly those with Revision 1.4 PCBs, may encounter issues due to the newly added PSRAM component. This is because certain Revision 1.4 boards use the N16R2 variant of the ESP32S3, which requires a different configuration for proper PSRAM booting.
   
   For assistance, please contact me via [Discord](https://discord.gg/t2d34dvmBf) or open an issue on [GitHub](https://github.com/azoninc/doorman/issues).

- **Hexadecimal Telegram-String Length changed**  
   With the telegram parser now fixed, the hexadecimal string representation has been updated to correctly display the [Last Bus Telegram](https://doorman.azon.ai/reference/entities#last-bus-telegram) sensor.

- **Separate Event entities**  
   [Skaronator](https://github.com/azoninc/doorman/pull/37) introduced separate event entities for each physical doorbell button.  
   This enhancement enables event tracking on a per-button basis, providing more granular and precise support for doorbell interactions.  
   You will need to adjust your automations if you previously used the Doorbell Pattern Event Entity. Additionally, the event types have been changed.

   👉 **Check the [Entities](https://doorman.azon.ai/reference/entities#events) for details!**

- **Intercom Models Renamed**  
   As part of streamlining the models for each manufacturer, you may need to reconfigure your intercom model.
   Now, you can also see the Koch and Scantron models.

   👉 **Check the [Model Setting availability](https://doorman.azon.ai/reference/esphome-component-device#model-setting-availability) for details!**

- **Intercom Settings Updated**  
   To accommodate compatibility with new models, the settings `ringtone_door_call` and `volume_handset` have been renamed.  

   👉 **Refer to the [Setting Types](https://doorman.azon.ai/reference/esphome-component-device#setting-types) for the updated names and additional settings!**

## 2024.11.2
### ✨ Improvements
- **Fixed open door telegram**  
   Use the short open door telegram instead of the long one (with serial number) as this seems to cause issues on some setups.

## 2024.11.1
### ✨ Improvements
- **Fixed dev branch name**  
   Updated the development branch name to resolve future issues.

### 📝 Other Updates
- **Switch Nuki Component branch**  
   Migrated the `nuki_lock` component to the main branch as the new features got merged.

## 2024.11.0
### 🚀 What's New?
- **TC:BUS Protocol Support**  
   Unleash more power with the **new protocol support**!
   You can now use intuitive telegram types with parameters like `address`, `payload`, and `serial_number`.  

   👉 **Explore the [Supported Telegrams](https://doorman.azon.ai/reference/esphome-component#telegram-types)**

- **Interactive Setup Enhancements**  
   The system now **remembers** your indoor station's serial number and automatically detects any additional outdoor stations during setup.

- **Expanded Doorbell Functionality**  
   Got more than one entrance? No problem! Your **doorbell and phone pickup patterns** now work seamlessly for a **second entrance**.

- **New Memory Management Tools**  
   You can now **customize ringtones** and **adjust volumes** of indoor stations.  

   👉 **Check the [Supported Models and Settings](https://doorman.azon.ai/reference/esphome-component#model-setting-availability)**

- **Programming Mode Actions**  
   Just **toggle the control unit's programming mode** using ESPHome for instant actions.

- **New Nuki Lock Settings**  
   With this release, we fully harness the expanded settings options of the Nuki Lock component, unlocking enhanced customization and control for an elevated user experience.

### ✨ Improvements
- **Better Entity Grouping**  
   Navigate with ease! **Entities** are now more logically grouped on the web interface for effortless control and access.

- **Simplified ESPHome Configuration**  
   We've made the ESPHome config files **more modular**! Configurations are now split into separate add-ons for smoother management.

- **Doorman Discovery**  
   We've introduced a new custom protocol that enables seamless discovery of other devices running this firmware for troubleshooting, as well as those utilizing the [custom Doorman firmware](https://doorman.azon.ai/guide/firmware/custom-firmware) .

### 📝 Other Updates
- **Component Name Change**  
   The `tcs_intercom` component has been renamed to **`tc_bus`** and merged into this repository. All documentation is now centralized [here](https://doorman.azon.ai/reference/esphome-component).

### 🚨 Breaking Changes
- **Re-setup Required!**  
   The new protocol means you'll need to **reconfigure** your system. Old stored telegrams won't work anymore. Simply **press the apartment or entrance doorbell** to start the setup again.  

   👉 **Check the [setup guide](https://doorman.azon.ai/guide/getting-started#interactive-setup) for details!**

- **New Service Names**  
   We've made changes to the Home Assistant service names to make them easier to understand and use:
   - **Old Format**:
     ```yaml
     service: esphome.doorman_s3_send_tcs_telegram
     data:
       telegram: 0x1C30BA41
     ```
   - **New Format**:
     ```yaml
     service: esphome.doorman_s3_send_tc_telegram_raw
     data:
       telegram: 0x1C30BA41
     ```
   - **New User-Friendly Option**:
     ```yaml
     service: esphome.doorman_s3_send_tc_telegram
     data:
       type: floor_call  # Telegram type (e.g., 'floor_call', 'door_open')
       address: 0        # Address, for example the Outdoor Station
       payload: 0        # Data payload
       serial_number: 0  # Indoor Station serial number
     ```
     **Why it's awesome**: It's now **more readable** and lets you **easily specify** telegram types!


## 2024.8.5
### 🚀 What's New?
- **Enhanced Interactive Setup**  
   Setup is even easier! **Automatically capture and store bus telegrams** during first-time setup if no previous telegrams are detected.

### ✨ Improvements
- **Dashboard Import Fix**  
   Fixed those pesky import file name issues—no more confusion!

- **Better Status Colors**  
   We've revamped the **status colors** to improve visibility and clarity, making it easier to track everything at a glance.

### 📝 Other Updates
- **Development Builds**  
   We now use the [tcs_intercom](<https://github.com/azoninc/esphome_tcs_intercom>) development branch for development builds.


## 2024.8.3
### 🚀 What's New?
- **Simplified Setup**  
   Initial setup is now a breeze with options like **Access Point**, **Improv Serial**, or **Improv BLE**.

- **Runtime Configuration**  
   Easily configure **bus telegrams** and settings on the fly!

- **New Event Entities**  
   New entities for doorbell and handset patterns (like **entrance or apartment doorbell**, and **lift handset**).

- **Ring to Open 2.0**  
   Enjoy an enhanced **Ring to Open** mode with fully customizable timeout settings.

- **New Door Opener Button**  
   Added a **button for secondary door** controls (if applicable).

- **Hallway Light Button**  
   Turn on your hallway lights with the new **dedicated button** (if applicable).

- **HTTP OTA Updates**  
   Seamlessly upgrade to the latest Doorman firmware via **Home Assistant**—no need for ESPHome Dashboard!

### ✨ Improvements
- **Direct Standard Firmware Updates**  
   Now you can **install or update** the standard firmware directly from the documentation page. No need to compile it separately!

- **General Tweaks**  
   Several small but useful improvements for a smoother experience.

### 📝 **Other Updates**
- **Webserver Enabled**  
   The webserver feature is now enabled for quicker access.

### 🚨 Breaking Changes
- **Telegram Reset**  
   Due to the simplified setup process and configurable telegrams, the substituations are not used anymore. Thus you'll need to **reconfigure** them using the new input entities.
   
- **Minimum ESPHome Version Set**  
   We've bumped the minimum required version to **2024.8.0**.
