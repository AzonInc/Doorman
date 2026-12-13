---
description: Reference guide for all TC:BUS entities, detailing their functions, usage, and configuration.
---

# TC:BUS Entities
On this page, you can view all the entities related to TC:BUS.

## Binary Sensors

### Entrance Doorbell <Badge type="tip" text="entrance_doorbell" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `door_call` telegram type with the entrance door station `address` is received.

### Second Entrance Doorbell <Badge type="tip" text="second_entrance_doorbell" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `door_call` telegram type with the second entrance door station `address` is received.

### Apartment Doorbell <Badge type="tip" text="apartment_doorbell" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `floor_call` telegram type is received.

### Pick up phone <Badge type="tip" text="pick_up_phone" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `start_talking` telegram type is received.

### Pick up phone (door call) <Badge type="tip" text="pick_up_phone_door_call" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `start_talking_door_call` telegram type is received.

### Hang up phone <Badge type="tip" text="hang_up_phone" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `stop_talking` telegram type is received.

### Hang up phone (door call) <Badge type="tip" text="hang_up_phone_door_call" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `stop_talking_door_call` telegram type is received.

### Function Button <Badge type="tip" text="function_button" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `control_function` telegram type is received.

### Light Button <Badge type="tip" text="light_button" /> <Badge type="info" text="Disabled by default" />
Activates whenever the `light` telegram type is received.

### Door readiness <Badge type="tip" text="door_readiness" /> <Badge type="info" text="Disabled by default" />
Activates whenever the door readiness is active.


## Text Sensors

### Last Telegram <Badge type="tip" text="last_bus_telegram" />
Reports every published telegram on the bus.


## Switches

### Setup Mode <Badge type="tip" text="doorman_setup_mode" />
Toggles the [Interactive Setup](../guide/getting-started#interactive-setup) Mode to easily setup your Doorman.

### Ring To Open <Badge type="tip" text="rto_central" />
Toggles the [Ring To Open](../guide/features/ring-to-open) automation for the specified doors.

::: tip
You can define the doors with the [RTO: Central Toggle - Door Selection](#rto-central-toggle-door-selection) select.
:::

### RTO: Entrance Door <Badge type="tip" text="rto_entrance_door" /> <Badge type="info" text="Disabled by default" />
Controls the [Ring To Open](../guide/features/ring-to-open) automation of the entrance door.

### RTO: Second Entrance Door <Badge type="tip" text="rto_second_entrance_door" /> <Badge type="info" text="Disabled by default" />
Controls the [Ring To Open](../guide/features/ring-to-open) automation of the second entrance door.

### RTO: Apartment Door <Badge type="tip" text="rto_apartment_door" /> <Badge type="info" text="Nuki Bridge only" /> <Badge type="info" text="Disabled by default" />
Controls the [Ring To Open](../guide/features/ring-to-open) automation of the apartment door.

### RTO: Confirmation <Badge type="tip" text="rto_confirmation" /> <Badge type="info" text="Disabled by default" />
Controls the turn-on doorbell-confirmation for the [Ring To Open](../guide/features/ring-to-open) automation.

### RGB Status LED: Show Ring To Open Status <Badge type="tip" text="rto_led_status" /> <Badge type="info" text="Disabled by default" />
Controls the Status LED for the [Ring To Open](../guide/features/ring-to-open) automation.

### Ringtone: Mute <Badge type="tip" text="indoor_station_ringtone_mute" />
Mutes the indoor station ringtone.

### Auto Answer after Internal Call <Badge type="tip" text="indoor_station_auto_answer_call" /> <Badge type="info" text="Disabled by default" />
Automatically answers the call after an internal call.

### Unlimited Call Time <Badge type="tip" text="indoor_station_call_time_unlimited" /> <Badge type="info" text="Disabled by default" />
Disables the automatic end of a call.

### Long Door Opener Protocol <Badge type="tip" text="indoor_station_use_long_door_opener_protocol" /> <Badge type="info" text="Disabled by default" />
Lets the indoor station always send the long door opener telegram including its serial number.

### Ringtone: Prevent Changes <Badge type="tip" text="indoor_station_ringtone_selection_lock" /> <Badge type="info" text="Disabled by default" />
Prevents the ringtones from being changed on the indoor station itself.

### Ringtone: Prevent Muting <Badge type="tip" text="indoor_station_ringtone_mute_button_lock" /> <Badge type="info" text="Disabled by default" />
Disables the ringtone mute button of the indoor station.

### Volume: Separate Door and Internal Call <Badge type="tip" text="indoor_station_separate_call_volumes" /> <Badge type="info" text="Disabled by default" />
Uses separate handset volumes for door calls and internal calls.

### Push to Talk <Badge type="tip" text="indoor_station_push_to_talk" /> <Badge type="info" text="Disabled by default" />
Permanently enables push to talk instead of handsfree talking.

### Door Opener: Automatic Delay <Badge type="tip" text="indoor_station_door_opener_automatic_delay" /> <Badge type="info" text="Disabled by default" />
Delays the door opener automatic by three seconds.

### Floor Door Opener <Badge type="tip" text="indoor_station_floor_door_opener" /> <Badge type="info" text="Disabled by default" />
Enables the floor door opener function.

### Door Opener: LED Blink on Call <Badge type="tip" text="indoor_station_door_opener_led_blink_in_call" /> <Badge type="info" text="Disabled by default" />
Lets the door opener LED blink during a call.

### Ambient Light: Standby <Badge type="tip" text="indoor_station_ambient_light_in_standby" /> <Badge type="info" text="Disabled by default" />
Turns the ambient light on while the indoor station is in standby.

### Ambient Light: Call Indicator <Badge type="tip" text="indoor_station_ambient_light_on_call" /> <Badge type="info" text="Disabled by default" />
Uses the ambient light as call indicator.

### Ambient Light: Prevent Manual Control <Badge type="tip" text="indoor_station_ambient_light_manual_lock" /> <Badge type="info" text="Disabled by default" />
Prevents the ambient light from being switched on the indoor station itself.

### Video: Privacy Lock <Badge type="tip" text="indoor_station_video_privacy_lock" /> <Badge type="info" text="Disabled by default" />
Only shows the video image when this indoor station was called.

### Video: Show on Parallel Call <Badge type="tip" text="indoor_station_video_on_parallel_call" /> <Badge type="info" text="Disabled by default" />
Shows the video image when the indoor station rings because of its parallel serial number.

### Video: Show on Floor Call <Badge type="tip" text="indoor_station_floor_video" /> <Badge type="info" text="Disabled by default" />
Shows the video image on floor calls.

### Use 32-Bit Door Protocol <Badge type="tip" text="use_32_open_door_protocol" /> <Badge type="info" text="Disabled by default" />
This guarantees the long door opener telegram is used and adds a serial number to the short door opener telegram.

## Buttons

### Identify <Badge type="tip" text="identify_indoor_station" /> <Badge type="info" text="Disabled by default" />
Quickly identifies your indoor station model and saves it.
::: note
Not all models are supported as old models might not support this feature.
:::

### Read Memory <Badge type="tip" text="read_indoor_station_memory" /> <Badge type="info" text="Disabled by default" />
Reads the memory of the indoor station with the specified serial number.


## Numbers

### Serial Number <Badge type="tip" text="indoor_station_serial_number" />
Sets the indoor station serial number for the telegram builder/parser.

### Entrance Station Address <Badge type="tip" text="entrance_door_station_address" /> <Badge type="info" text="Disabled by default" />
Sets the address of the entrance outdoor station.

### Second Entrance Station Address <Badge type="tip" text="second_entrance_door_station_address" /> <Badge type="info" text="Disabled by default" />
Sets the address of the second entrance outdoor station.

### Volume: Ringtone <Badge type="tip" text="indoor_station_volume_ringtone" />
Sets the indoor station ringtone volume.

### Volume: Handset Door Call <Badge type="tip" text="indoor_station_volume_handset_door_call" />
Sets the indoor station handset door call volume.

### Volume: Handset Internal Call <Badge type="tip" text="indoor_station_volume_handset_internal_call" /> <Badge type="info" text="Disabled by default" />
Sets the indoor station handset internal call volume.

### Parallel Serial Number 2 <Badge type="tip" text="indoor_station_parallel_serial_number_2" /> <Badge type="info" text="Disabled by default" />
Sets the second parallel serial number. It is also the target of the internal call of the light button.

### Function Button: LED <Badge type="tip" text="indoor_station_function_button_led" /> <Badge type="info" text="Disabled by default" />
Enables the LED of the function button. It is switched by the two control functions below.

### Function Button: LED Serial Number <Badge type="tip" text="indoor_station_function_button_led_serial_number" /> <Badge type="info" text="Disabled by default" />
Sets the serial number of the device whose control functions switch the LED of the function button. `1048575` uses the own serial number of the indoor station.

### Function Button: LED Control Function 1 <Badge type="tip" text="indoor_station_function_button_led_control_function_1" /> <Badge type="info" text="Disabled by default" />
Sets the first control function the LED of the function button reacts to.

### Function Button: LED Control Function 2 <Badge type="tip" text="indoor_station_function_button_led_control_function_2" /> <Badge type="info" text="Disabled by default" />
Sets the second control function the LED of the function button reacts to.

### Function Button: Serial Number <Badge type="tip" text="indoor_station_function_button_serial_number" /> <Badge type="info" text="Disabled by default" />
Sets the serial number which the function button uses for call forwarding and internal calls.

### Video: Duration <Badge type="tip" text="indoor_station_video_duration" /> <Badge type="info" text="Disabled by default" />
Sets the time in seconds until the video image turns off. `0` means unlimited.

### Video: Brightness <Badge type="tip" text="indoor_station_video_brightness" /> <Badge type="info" text="Disabled by default" />
Sets the brightness of the video image.

### Video: Contrast <Badge type="tip" text="indoor_station_video_contrast" /> <Badge type="info" text="Disabled by default" />
Sets the contrast of the video image.

### Video: Hue <Badge type="tip" text="indoor_station_video_hue" /> <Badge type="info" text="Disabled by default" />
Sets the hue of the video image.


## Texts

### Entrance Door Pre-Open-Telegrams <Badge type="tip" text="entrance_door_before_open_cmds" /> <Badge type="info" text="Disabled by default" />
Specify a list of hex-telegrams (separated by semicolons) to be sent on the bus before the `open_door` telegram is issued.

### Second Entrance Door Pre-Open-Telegrams <Badge type="tip" text="second_entrance_door_before_open_cmds" /> <Badge type="info" text="Disabled by default" />
Specify a list of hex-telegrams (separated by semicolons) to be sent on the bus before the `open_door` telegram is issued.


## Selects

### RTO: Central Toggle - Door Selection <Badge type="tip" text="rto_central_doors" />
Defines the doors for which the central `Ring To Open` switch will toggle the [Ring To Open](../guide/features/ring-to-open) automation.

##### Modes:
- **Entrance**
- **Second Entrance**
- **Any Entrance**
- **Apartment** (Nuki Bridge firmware only)
- **Any Entrance & Apartment** (Nuki Bridge firmware only)

### RTO: Entrance Door - Delay <Badge type="tip" text="rto_entrance_door_delay" />
This sets the door opener delay used by the [Ring To Open](../guide/features/ring-to-open) automation.  
To prevent interference with ring pattern detection, the delay starts at **2 seconds** — unless you're using the **`single`** ring pattern condition, which allows shorter delays.

##### Available options:

* **0–1 seconds** → only applies when using the **`single`** ring pattern
* **2–25 seconds**
* **Random** → picks a value in the valid range automatically

### RTO: Second Entrance Door - Delay <Badge type="tip" text="rto_second_entrance_door_delay" /> <Badge type="info" text="Disabled by default" />
This sets the door opener delay used by the [Ring To Open](../guide/features/ring-to-open) automation.  
To prevent interference with ring pattern detection, the delay starts at **2 seconds** — unless you're using the **`single`** ring pattern condition, which allows shorter delays.

##### Available options:

* **0–1 seconds** → only applies when using the **`single`** ring pattern
* **2–25 seconds**
* **Random** → picks a value in the valid range automatically

### RTO: Apartment Door - Delay <Badge type="tip" text="rto_apartment_door_delay" /> <Badge type="info" text="Nuki Bridge only" /> <Badge type="info" text="Disabled by default" />
This sets the door opener delay used by the [Ring To Open](../guide/features/ring-to-open) automation.  
To prevent interference with ring pattern detection, the delay starts at **2 seconds** — unless you're using the **`single`** ring pattern condition, which allows shorter delays.

##### Available options:

* **0–1 seconds** → only applies when using the **`single`** ring pattern
* **2–25 seconds**
* **Random** → picks a value in the valid range automatically

### RTO: Entrance Door - Timeout <Badge type="tip" text="rto_entrance_door_timeout_mode" />
Sets the timeout mode for the [Ring To Open](../guide/features/ring-to-open) automation.

##### Modes:
- **Ring once**
- **5 to 60 minutes**
- **Never**

### RTO: Second Entrance Door - Timeout <Badge type="tip" text="rto_second_entrance_door_timeout_mode" /> <Badge type="info" text="Disabled by default" />
Sets the timeout mode for the [Ring To Open](../guide/features/ring-to-open) automation.

##### Modes:
- **Ring once**
- **5 to 60 minutes**
- **Never**

### RTO: Apartment Door - Timeout <Badge type="tip" text="rto_apartment_door_timeout_mode" /> <Badge type="info" text="Nuki Bridge only" /> 
Sets the timeout mode for the [Ring To Open](../guide/features/ring-to-open) automation.

##### Modes:
- **Ring once**
- **5 to 60 minutes**
- **Never**

### RTO: Entrance Door - Pattern Condition <Badge type="tip" text="rto_entrance_door_pattern_condition" />
Defines the trigger pattern condition of the [Ring To Open](../guide/features/ring-to-open) automation.

##### Options:
- **single**
- **double**
- **triple**
- **quadruple**

### RTO: Second Entrance Door - Pattern Condition <Badge type="tip" text="rto_second_entrance_door_pattern_condition" /> <Badge type="info" text="Disabled by default" />
Defines the trigger pattern condition of the [Ring To Open](../guide/features/ring-to-open) automation.

##### Options:
- **single**
- **double**
- **triple**
- **quadruple**

### RTO: Apartment Door - Pattern Condition <Badge type="tip" text="rto_apartment_door_pattern_condition" /> <Badge type="info" text="Nuki Bridge only" /> <Badge type="info" text="Disabled by default" />
Defines the trigger pattern condition of the [Ring To Open](../guide/features/ring-to-open) automation.

##### Options:
- **single**
- **double**
- **triple**
- **quadruple**

### RTO: Central Toggle - Trigger <Badge type="tip" text="rto_toggle_trigger" /> <Badge type="info" text="Disabled by default" />
Defines the trigger to toggle the [Ring To Open](../guide/features/ring-to-open) automation.

##### Options:
- **Manual**
- **Function Button**
- **External Button**

### Indoor Station Model <Badge type="tip" text="indoor_station_model" /> <Badge type="info" text="Disabled by default" />
Sets the intercom indoor station model. Check the [Supported Models and Settings](esphome-component-device#model-setting-availability) to see your options.

### Ringtone: Entrance Door Call <Badge type="tip" text="indoor_station_ringtone_entrance_door_call" />
Sets the indoor station ringtone for entrance door calls.

##### Options:
- **Ringtone 1 ... 13**

### Ringtone: Second Entrance Door Call <Badge type="tip" text="indoor_station_ringtone_second_entrance_door_call" /> <Badge type="info" text="Disabled by default" />
Sets the indoor station ringtone for second entrance door calls.

##### Options:
- **Ringtone 1 ... 13**

### Ringtone: Floor Call <Badge type="tip" text="indoor_station_ringtone_floor_call" />
Sets the indoor station ringtone for floor calls.

##### Options:
- **Ringtone 1 ... 13**

### Ringtone: Internal Call <Badge type="tip" text="indoor_station_ringtone_internal_call" /> <Badge type="info" text="Disabled by default" />
Sets the indoor station ringtone for internal calls.

##### Options:
- **Ringtone 1 ... 13**

### Function Button: Action <Badge type="tip" text="indoor_station_function_button_action" /> <Badge type="info" text="Disabled by default" />
Sets what the function button of the indoor station does.

### Light Button: Action <Badge type="tip" text="indoor_station_light_button_action" /> <Badge type="info" text="Disabled by default" />
Sets what the light button of the indoor station does.


## Locks

### Entrance Door <Badge type="tip" text="entrance_door" />
Represents the entrance door of the building. Only the `Open` and `Unlock` actions are supported.

### Second Entrance Door <Badge type="tip" text="second_entrance_door" /> <Badge type="info" text="Disabled by default" />
Represents the second entrance door of the building. Only the `Open` and `Unlock` actions are supported.


## Events

### Entrance Doorbell <Badge type="tip" text="entrance_doorbell_pattern" />
Triggers each time a doorbell pattern is detected at the entrance. Learn more about pattern events [here](../guide/features/pattern-events).

##### Event Types
- **ring**
- **double**
- **triple**
- **quadruple**

### Second Entrance Doorbell <Badge type="tip" text="second_entrance_doorbell_pattern" /> <Badge type="info" text="Disabled by default" />
Triggers each time a doorbell pattern is detected at the second entrance. Learn more about pattern events [here](../guide/features/pattern-events).

##### Event Types
- **ring**
- **double**
- **triple**
- **quadruple**

### Apartment Doorbell <Badge type="tip" text="apartment_doorbell_pattern" />
Triggers each time a doorbell pattern is detected at the apartment. Learn more about pattern events [here](../guide/features/pattern-events).

##### Event Types
- **ring**
- **double**
- **triple**
- **quadruple**

### Phone pick up <Badge type="tip" text="phone_pick_up_pattern" /> <Badge type="info" text="Disabled by default" />
Triggers each time a phone pick up pattern is detected. Learn more about pattern events [here](../guide/features/pattern-events).

##### Event Types
- **single**
- **double**
- **triple**
- **quadruple**


## Lights

### Hallway Light <Badge type="tip" text="hallway_light" /> <Badge type="info" text="Disabled by default" />
Turns on the light by sending a `light` telegram on the bus.