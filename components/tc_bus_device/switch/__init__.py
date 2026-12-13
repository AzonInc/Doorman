import esphome.codegen as cg
from esphome.components import switch
import esphome.config_validation as cv
from esphome.const import (
    ENTITY_CATEGORY_CONFIG,
    DEVICE_CLASS_SWITCH
)
from .. import CONF_TC_BUS_DEVICE_ID, TCBusDeviceComponent, tc_bus_ns

UseLongDoorOpenerProtocolSwitch = tc_bus_ns.class_("UseLongDoorOpenerProtocolSwitch", switch.Switch)
RingtoneMuteSwitch = tc_bus_ns.class_("RingtoneMuteSwitch", switch.Switch)
AutoAnswerCallSwitch = tc_bus_ns.class_("AutoAnswerCallSwitch", switch.Switch)
CallingRequiresDoorReadinessSwitch = tc_bus_ns.class_("CallingRequiresDoorReadinessSwitch", switch.Switch)
DoorOpenerRequiresActiveCallSwitch = tc_bus_ns.class_("DoorOpenerRequiresActiveCallSwitch", switch.Switch)
DoorOpenerRequiresDoorReadinessSwitch = tc_bus_ns.class_("DoorOpenerRequiresDoorReadinessSwitch", switch.Switch)
AddressLockSwitch = tc_bus_ns.class_("AddressLockSwitch", switch.Switch)
CallTimeUnlimitedSwitch = tc_bus_ns.class_("CallTimeUnlimitedSwitch", switch.Switch)
RingtoneSelectionLockSwitch = tc_bus_ns.class_("RingtoneSelectionLockSwitch", switch.Switch)
RingtoneMuteButtonLockSwitch = tc_bus_ns.class_("RingtoneMuteButtonLockSwitch", switch.Switch)
AmbientLightInStandbySwitch = tc_bus_ns.class_("AmbientLightInStandbySwitch", switch.Switch)
AmbientLightManualLockSwitch = tc_bus_ns.class_("AmbientLightManualLockSwitch", switch.Switch)
AmbientLightOnCallSwitch = tc_bus_ns.class_("AmbientLightOnCallSwitch", switch.Switch)
SeparateCallVolumesSwitch = tc_bus_ns.class_("SeparateCallVolumesSwitch", switch.Switch)
DoorOpenerAutomaticDelaySwitch = tc_bus_ns.class_("DoorOpenerAutomaticDelaySwitch", switch.Switch)
FloorDoorOpenerSwitch = tc_bus_ns.class_("FloorDoorOpenerSwitch", switch.Switch)
PushToTalkSwitch = tc_bus_ns.class_("PushToTalkSwitch", switch.Switch)
VideoPrivacyLockSwitch = tc_bus_ns.class_("VideoPrivacyLockSwitch", switch.Switch)
FunctionButtonLedSwitch = tc_bus_ns.class_("FunctionButtonLedSwitch", switch.Switch)
VideoOnParallelCallSwitch = tc_bus_ns.class_("VideoOnParallelCallSwitch", switch.Switch)
DoorOpenerLedBlinkInCallSwitch = tc_bus_ns.class_("DoorOpenerLedBlinkInCallSwitch", switch.Switch)
FloorVideoSwitch = tc_bus_ns.class_("FloorVideoSwitch", switch.Switch)
LightFunctionSwitch = tc_bus_ns.class_("LightFunctionSwitch", switch.Switch)
ProgrammingLockSwitch = tc_bus_ns.class_("ProgrammingLockSwitch", switch.Switch)

CONF_USE_LONG_DOOR_OPENER_PROTOCOL = "use_long_door_opener_protocol"
CONF_RINGTONE_MUTE = "ringtone_mute"
CONF_AUTO_ANSWER_CALL = "auto_answer_call"
CONF_CALLING_REQUIRES_DOOR_READINESS = "calling_requires_door_readiness"
CONF_DOOR_OPENER_REQUIRES_ACTIVE_CALL = "door_opener_requires_active_call"
CONF_DOOR_OPENER_REQUIRES_DOOR_READINESS = "door_opener_requires_door_readiness"
CONF_ADDRESS_LOCK = "address_lock"
CONF_CALL_TIME_UNLIMITED = "call_time_unlimited"
CONF_RINGTONE_SELECTION_LOCK = "ringtone_selection_lock"
CONF_RINGTONE_MUTE_BUTTON_LOCK = "ringtone_mute_button_lock"
CONF_AMBIENT_LIGHT_IN_STANDBY = "ambient_light_in_standby"
CONF_AMBIENT_LIGHT_MANUAL_LOCK = "ambient_light_manual_lock"
CONF_AMBIENT_LIGHT_ON_CALL = "ambient_light_on_call"
CONF_SEPARATE_CALL_VOLUMES = "separate_call_volumes"
CONF_DOOR_OPENER_AUTOMATIC_DELAY = "door_opener_automatic_delay"
CONF_FLOOR_DOOR_OPENER = "floor_door_opener"
CONF_PUSH_TO_TALK = "push_to_talk"
CONF_VIDEO_PRIVACY_LOCK = "video_privacy_lock"
CONF_FUNCTION_BUTTON_LED = "function_button_led"
CONF_VIDEO_ON_PARALLEL_CALL = "video_on_parallel_call"
CONF_DOOR_OPENER_LED_BLINK_IN_CALL = "door_opener_led_blink_in_call"
CONF_FLOOR_VIDEO = "floor_video"
CONF_LIGHT_FUNCTION = "light_function"
CONF_PROGRAMMING_LOCK = "programming_lock"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_TC_BUS_DEVICE_ID): cv.use_id(TCBusDeviceComponent),
        cv.Optional(CONF_USE_LONG_DOOR_OPENER_PROTOCOL): switch.switch_schema(
            UseLongDoorOpenerProtocolSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:flash-alert"
        ),
        cv.Optional(CONF_RINGTONE_MUTE): switch.switch_schema(
            RingtoneMuteSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:mute"
        ),
        cv.Optional(CONF_AUTO_ANSWER_CALL): switch.switch_schema(
            AutoAnswerCallSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:todo"
        ),
        cv.Optional(CONF_CALLING_REQUIRES_DOOR_READINESS): switch.switch_schema(
            CallingRequiresDoorReadinessSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:todo"
        ),
        cv.Optional(CONF_DOOR_OPENER_REQUIRES_ACTIVE_CALL): switch.switch_schema(
            DoorOpenerRequiresActiveCallSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:todo"
        ),
        cv.Optional(CONF_DOOR_OPENER_REQUIRES_DOOR_READINESS): switch.switch_schema(
            DoorOpenerRequiresDoorReadinessSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:todo"
        ),
        cv.Optional(CONF_ADDRESS_LOCK): switch.switch_schema(
            AddressLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lock"
        ),
        cv.Optional(CONF_CALL_TIME_UNLIMITED): switch.switch_schema(
            CallTimeUnlimitedSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:timer-off"
        ),
        cv.Optional(CONF_RINGTONE_SELECTION_LOCK): switch.switch_schema(
            RingtoneSelectionLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lock"
        ),
        cv.Optional(CONF_RINGTONE_MUTE_BUTTON_LOCK): switch.switch_schema(
            RingtoneMuteButtonLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lock"
        ),
        cv.Optional(CONF_AMBIENT_LIGHT_IN_STANDBY): switch.switch_schema(
            AmbientLightInStandbySwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lightbulb-night"
        ),
        cv.Optional(CONF_AMBIENT_LIGHT_MANUAL_LOCK): switch.switch_schema(
            AmbientLightManualLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lock"
        ),
        cv.Optional(CONF_AMBIENT_LIGHT_ON_CALL): switch.switch_schema(
            AmbientLightOnCallSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lightbulb-on"
        ),
        cv.Optional(CONF_SEPARATE_CALL_VOLUMES): switch.switch_schema(
            SeparateCallVolumesSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-equal"
        ),
        cv.Optional(CONF_DOOR_OPENER_AUTOMATIC_DELAY): switch.switch_schema(
            DoorOpenerAutomaticDelaySwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:timer-sand"
        ),
        cv.Optional(CONF_FLOOR_DOOR_OPENER): switch.switch_schema(
            FloorDoorOpenerSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:door-open"
        ),
        cv.Optional(CONF_PUSH_TO_TALK): switch.switch_schema(
            PushToTalkSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:account-voice"
        ),
        cv.Optional(CONF_VIDEO_PRIVACY_LOCK): switch.switch_schema(
            VideoPrivacyLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:eye-off"
        ),
        cv.Optional(CONF_FUNCTION_BUTTON_LED): switch.switch_schema(
            FunctionButtonLedSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:led-on"
        ),
        cv.Optional(CONF_VIDEO_ON_PARALLEL_CALL): switch.switch_schema(
            VideoOnParallelCallSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:video"
        ),
        cv.Optional(CONF_DOOR_OPENER_LED_BLINK_IN_CALL): switch.switch_schema(
            DoorOpenerLedBlinkInCallSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:led-on"
        ),
        cv.Optional(CONF_FLOOR_VIDEO): switch.switch_schema(
            FloorVideoSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:video"
        ),
        cv.Optional(CONF_LIGHT_FUNCTION): switch.switch_schema(
            LightFunctionSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lightbulb"
        ),
        cv.Optional(CONF_PROGRAMMING_LOCK): switch.switch_schema(
            ProgrammingLockSwitch,
            device_class=DEVICE_CLASS_SWITCH,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:lock"
        ),
    }
)

async def to_code(config):
    tc_bus_device_component = await cg.get_variable(config[CONF_TC_BUS_DEVICE_ID])

    if use_long_door_opener_protocol := config.get(CONF_USE_LONG_DOOR_OPENER_PROTOCOL):
        s = await switch.new_switch(use_long_door_opener_protocol)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_use_long_door_opener_protocol_switch(s))

    if ringtone_mute := config.get(CONF_RINGTONE_MUTE):
        s = await switch.new_switch(ringtone_mute)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_mute_switch(s))

    if auto_answer_call := config.get(CONF_AUTO_ANSWER_CALL):
        s = await switch.new_switch(auto_answer_call)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_auto_answer_call_switch(s))

    if calling_requires_door_readiness := config.get(CONF_CALLING_REQUIRES_DOOR_READINESS):
        s = await switch.new_switch(calling_requires_door_readiness)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_calling_requires_door_readiness_switch(s))

    if door_opener_requires_active_call := config.get(CONF_DOOR_OPENER_REQUIRES_ACTIVE_CALL):
        s = await switch.new_switch(door_opener_requires_active_call)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_opener_requires_active_call_switch(s))

    if door_opener_requires_door_readiness := config.get(CONF_DOOR_OPENER_REQUIRES_DOOR_READINESS):
        s = await switch.new_switch(door_opener_requires_door_readiness)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_opener_requires_door_readiness_switch(s))

    if address_lock := config.get(CONF_ADDRESS_LOCK):
        s = await switch.new_switch(address_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_address_lock_switch(s))

    if call_time_unlimited := config.get(CONF_CALL_TIME_UNLIMITED):
        s = await switch.new_switch(call_time_unlimited)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_call_time_unlimited_switch(s))

    if ringtone_selection_lock := config.get(CONF_RINGTONE_SELECTION_LOCK):
        s = await switch.new_switch(ringtone_selection_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_selection_lock_switch(s))

    if ringtone_mute_button_lock := config.get(CONF_RINGTONE_MUTE_BUTTON_LOCK):
        s = await switch.new_switch(ringtone_mute_button_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_mute_button_lock_switch(s))

    if ambient_light_in_standby := config.get(CONF_AMBIENT_LIGHT_IN_STANDBY):
        s = await switch.new_switch(ambient_light_in_standby)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ambient_light_in_standby_switch(s))

    if ambient_light_manual_lock := config.get(CONF_AMBIENT_LIGHT_MANUAL_LOCK):
        s = await switch.new_switch(ambient_light_manual_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ambient_light_manual_lock_switch(s))

    if ambient_light_on_call := config.get(CONF_AMBIENT_LIGHT_ON_CALL):
        s = await switch.new_switch(ambient_light_on_call)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ambient_light_on_call_switch(s))

    if separate_call_volumes := config.get(CONF_SEPARATE_CALL_VOLUMES):
        s = await switch.new_switch(separate_call_volumes)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_separate_call_volumes_switch(s))

    if door_opener_automatic_delay := config.get(CONF_DOOR_OPENER_AUTOMATIC_DELAY):
        s = await switch.new_switch(door_opener_automatic_delay)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_opener_automatic_delay_switch(s))

    if floor_door_opener := config.get(CONF_FLOOR_DOOR_OPENER):
        s = await switch.new_switch(floor_door_opener)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_floor_door_opener_switch(s))

    if push_to_talk := config.get(CONF_PUSH_TO_TALK):
        s = await switch.new_switch(push_to_talk)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_push_to_talk_switch(s))

    if video_privacy_lock := config.get(CONF_VIDEO_PRIVACY_LOCK):
        s = await switch.new_switch(video_privacy_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_privacy_lock_switch(s))

    if function_button_led := config.get(CONF_FUNCTION_BUTTON_LED):
        s = await switch.new_switch(function_button_led)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_led_switch(s))

    if video_on_parallel_call := config.get(CONF_VIDEO_ON_PARALLEL_CALL):
        s = await switch.new_switch(video_on_parallel_call)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_on_parallel_call_switch(s))

    if door_opener_led_blink_in_call := config.get(CONF_DOOR_OPENER_LED_BLINK_IN_CALL):
        s = await switch.new_switch(door_opener_led_blink_in_call)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_opener_led_blink_in_call_switch(s))

    if floor_video := config.get(CONF_FLOOR_VIDEO):
        s = await switch.new_switch(floor_video)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_floor_video_switch(s))

    if light_function := config.get(CONF_LIGHT_FUNCTION):
        s = await switch.new_switch(light_function)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_light_function_switch(s))

    if programming_lock := config.get(CONF_PROGRAMMING_LOCK):
        s = await switch.new_switch(programming_lock)
        await cg.register_parented(s, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_programming_lock_switch(s))