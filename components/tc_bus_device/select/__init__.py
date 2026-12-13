import esphome.codegen as cg
from esphome.components import select
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_TYPE
from esphome.core import CORE
from esphome.const import (
    ENTITY_CATEGORY_CONFIG,
)
from .. import CONF_TC_BUS_DEVICE, CONF_TC_BUS_DEVICE_ID, CONF_MODEL_IS, CONF_MODEL_AS, CONF_MODEL_CTRL, CONF_MODEL_EXT, CONF_RINGTONES, CONF_RINGTONE_SAME_AS_FIRST, TCBusDeviceComponent, tc_bus_ns

ModelSelect = tc_bus_ns.class_("ModelSelect", select.Select)
RingtoneEntranceDoorCallSelect = tc_bus_ns.class_("RingtoneEntranceDoorCallSelect", select.Select)
RingtoneSecondEntranceDoorCallSelect = tc_bus_ns.class_("RingtoneSecondEntranceDoorCallSelect", select.Select)
RingtoneFloorCallSelect = tc_bus_ns.class_("RingtoneFloorCallSelect", select.Select)
RingtoneInternalCallSelect = tc_bus_ns.class_("RingtoneInternalCallSelect", select.Select)
FunctionButtonActionSelect = tc_bus_ns.class_("FunctionButtonActionSelect", select.Select)
LightButtonActionSelect = tc_bus_ns.class_("LightButtonActionSelect", select.Select)
AcknowledgeToneSelect = tc_bus_ns.class_("AcknowledgeToneSelect", select.Select)

CONF_MODEL = "model"
CONF_RINGTONE_ENTRANCE_DOOR_CALL = "ringtone_entrance_door_call"
CONF_RINGTONE_SECOND_ENTRANCE_DOOR_CALL = "ringtone_second_entrance_door_call"
CONF_RINGTONE_FLOOR_CALL = "ringtone_floor_call"
CONF_RINGTONE_INTERNAL_CALL = "ringtone_internal_call"
CONF_FUNCTION_BUTTON_ACTION = "function_button_action"
CONF_LIGHT_BUTTON_ACTION = "light_button_action"
CONF_ACKNOWLEDGE_TONE = "acknowledge_tone"

# The position of an option is the value of the setting
CONF_FUNCTION_BUTTON_ACTIONS = [
    "Control Function 8",
    "Door Opener Automatic",
    "Call Forwarding",
    "Internal Call",
]

# The position of an option is the value of the setting
CONF_LIGHT_BUTTON_ACTIONS = [
    "Light",
    "Control Function 9",
    "Internal Call",
]

# The position of an option is the value of the setting
CONF_ACKNOWLEDGE_TONES = [
    "Default",
    "Tone when a call is established",
    "Short tone on door call",
    "No tone on door call",
]

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_TC_BUS_DEVICE_ID): cv.use_id(TCBusDeviceComponent),
        cv.Optional(CONF_MODEL): select.select_schema(
            ModelSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:doorbell-video"
        ),
        cv.Optional(CONF_RINGTONE_ENTRANCE_DOOR_CALL): select.select_schema(
            RingtoneEntranceDoorCallSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:music"
        ),
        cv.Optional(CONF_RINGTONE_SECOND_ENTRANCE_DOOR_CALL): select.select_schema(
            RingtoneSecondEntranceDoorCallSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:music"
        ),
        cv.Optional(CONF_RINGTONE_FLOOR_CALL): select.select_schema(
            RingtoneFloorCallSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:music"
        ),
        cv.Optional(CONF_RINGTONE_INTERNAL_CALL): select.select_schema(
            RingtoneInternalCallSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:music"
        ),
        cv.Optional(CONF_FUNCTION_BUTTON_ACTION): select.select_schema(
            FunctionButtonActionSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:gesture-tap-button"
        ),
        cv.Optional(CONF_LIGHT_BUTTON_ACTION): select.select_schema(
            LightButtonActionSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:gesture-tap-button"
        ),
        cv.Optional(CONF_ACKNOWLEDGE_TONE): select.select_schema(
            AcknowledgeToneSelect,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:music-note"
        ),
    }
)


async def to_code(config):
    tc_bus_device_component = await cg.get_variable(config[CONF_TC_BUS_DEVICE_ID])

    # Get device group from config entry
    device_group = ""
    tc_bus_devices = CORE.config.get(CONF_TC_BUS_DEVICE)
    if tc_bus_devices is not None:
        for tc_bus_device in tc_bus_devices:
            if tc_bus_device.get(CONF_ID) == config[CONF_TC_BUS_DEVICE_ID]:
                device_group = tc_bus_device.get(CONF_TYPE, "")

    # Map device group models
    group_to_options = {
        "indoor_station": CONF_MODEL_IS,
        "outdoor_station": CONF_MODEL_AS,
        "controller": CONF_MODEL_CTRL,
        "extension": CONF_MODEL_EXT,
    }
    model_options = ["None"] + group_to_options.get(device_group, [])

    if model := config.get(CONF_MODEL):
        sel = await select.new_select(
            model,
            options=model_options,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_model_select(sel))

    if ringtone_entrance_door_call := config.get(CONF_RINGTONE_ENTRANCE_DOOR_CALL):
        sel = await select.new_select(
            ringtone_entrance_door_call,
            options=CONF_RINGTONES,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_entrance_door_call_select(sel))

    if ringtone_second_entrance_door_call := config.get(CONF_RINGTONE_SECOND_ENTRANCE_DOOR_CALL):
        sel = await select.new_select(
            ringtone_second_entrance_door_call,
            options=CONF_RINGTONES + [CONF_RINGTONE_SAME_AS_FIRST],
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_second_entrance_door_call_select(sel))

    if ringtone_floor_call := config.get(CONF_RINGTONE_FLOOR_CALL):
        sel = await select.new_select(
            ringtone_floor_call,
            options=CONF_RINGTONES,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_floor_call_select(sel))

    if ringtone_internal_call := config.get(CONF_RINGTONE_INTERNAL_CALL):
        sel = await select.new_select(
            ringtone_internal_call,
            options=CONF_RINGTONES,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ringtone_internal_call_select(sel))

    if function_button_action := config.get(CONF_FUNCTION_BUTTON_ACTION):
        sel = await select.new_select(
            function_button_action,
            options=CONF_FUNCTION_BUTTON_ACTIONS,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_action_select(sel))

    if light_button_action := config.get(CONF_LIGHT_BUTTON_ACTION):
        sel = await select.new_select(
            light_button_action,
            options=CONF_LIGHT_BUTTON_ACTIONS,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_light_button_action_select(sel))

    if acknowledge_tone := config.get(CONF_ACKNOWLEDGE_TONE):
        sel = await select.new_select(
            acknowledge_tone,
            options=CONF_ACKNOWLEDGE_TONES,
        )
        await cg.register_parented(sel, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_acknowledge_tone_select(sel))