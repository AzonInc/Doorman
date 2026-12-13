import esphome.codegen as cg
from esphome.components import number
from esphome.components.number import NUMBER_MODES
import esphome.config_validation as cv
from esphome.const import (
    ENTITY_CATEGORY_CONFIG,
    CONF_MODE,
    DEVICE_CLASS_DURATION,
    UNIT_MILLISECOND,
    UNIT_SECOND,
)
from .. import CONF_TC_BUS_DEVICE_ID, TCBusDeviceComponent, tc_bus_ns

SidesNumber = tc_bus_ns.class_("SidesNumber", number.Number)
SerialNumberNumber = tc_bus_ns.class_("SerialNumberNumber", number.Number)
ParallelSerialNumberNumber = tc_bus_ns.class_("ParallelSerialNumberNumber", number.Number)
AddressNumber = tc_bus_ns.class_("AddressNumber", number.Number)

VolumeHandsetDoorCallNumber = tc_bus_ns.class_("VolumeHandsetDoorCallNumber", number.Number)
VolumeHandsetInternalCallNumber = tc_bus_ns.class_("VolumeHandsetInternalCallNumber", number.Number)
VolumeRingtoneNumber = tc_bus_ns.class_("VolumeRingtoneNumber", number.Number)

AddressDividerNumber = tc_bus_ns.class_("AddressDividerNumber", number.Number)
DoorReadinessDurationNumber = tc_bus_ns.class_("DoorReadinessDurationNumber", number.Number)
CallTimeDurationNumber = tc_bus_ns.class_("CallTimeDurationNumber", number.Number)
DoorOpenerDurationNumber = tc_bus_ns.class_("DoorOpenerDurationNumber", number.Number)
VasAddressDividerNumber = tc_bus_ns.class_("VasAddressDividerNumber", number.Number)
VideoBrightnessNumber = tc_bus_ns.class_("VideoBrightnessNumber", number.Number)
VideoContrastNumber = tc_bus_ns.class_("VideoContrastNumber", number.Number)
VideoHueNumber = tc_bus_ns.class_("VideoHueNumber", number.Number)
VideoDurationNumber = tc_bus_ns.class_("VideoDurationNumber", number.Number)
FunctionButtonSerialNumberNumber = tc_bus_ns.class_("FunctionButtonSerialNumberNumber", number.Number)
ParallelSerialNumber2Number = tc_bus_ns.class_("ParallelSerialNumber2Number", number.Number)
FunctionButtonLedSerialNumberNumber = tc_bus_ns.class_("FunctionButtonLedSerialNumberNumber", number.Number)
FunctionButtonLedControlFunction1Number = tc_bus_ns.class_("FunctionButtonLedControlFunction1Number", number.Number)
FunctionButtonLedControlFunction2Number = tc_bus_ns.class_("FunctionButtonLedControlFunction2Number", number.Number)
RingDurationNumber = tc_bus_ns.class_("RingDurationNumber", number.Number)
VolumeSpeechNumber = tc_bus_ns.class_("VolumeSpeechNumber", number.Number)
VolumeAcknowledgeToneNumber = tc_bus_ns.class_("VolumeAcknowledgeToneNumber", number.Number)

CONF_SIDES = "sides"
CONF_SERIAL_NUMBER = "serial_number"
CONF_PARALLEL_SERIAL_NUMBER = "parallel_serial_number"
CONF_ADDRESS = "address"

CONF_VOLUME_HANDSET_DOOR_CALL = "volume_handset_door_call"
CONF_VOLUME_HANDSET_INTERNAL_CALL = "volume_handset_internal_call"
CONF_VOLUME_RINGTONE = "volume_ringtone"

CONF_ADDRESS_DIVIDER = "address_divider"
CONF_DOOR_READINESS_DURATION = "door_readiness_duration"
CONF_CALL_TIME_DURATION = "call_time_duration"
CONF_DOOR_OPENER_DURATION = "door_opener_duration"
CONF_VAS_ADDRESS_DIVIDER = "vas_address_divider"
CONF_VIDEO_BRIGHTNESS = "video_brightness"
CONF_VIDEO_CONTRAST = "video_contrast"
CONF_VIDEO_HUE = "video_hue"
CONF_VIDEO_DURATION = "video_duration"
CONF_FUNCTION_BUTTON_SERIAL_NUMBER = "function_button_serial_number"
CONF_PARALLEL_SERIAL_NUMBER_2 = "parallel_serial_number_2"
CONF_FUNCTION_BUTTON_LED_SERIAL_NUMBER = "function_button_led_serial_number"
CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_1 = "function_button_led_control_function_1"
CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_2 = "function_button_led_control_function_2"
CONF_RING_DURATION = "ring_duration"
CONF_VOLUME_SPEECH = "volume_speech"
CONF_VOLUME_ACKNOWLEDGE_TONE = "volume_acknowledge_tone"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_TC_BUS_DEVICE_ID): cv.use_id(TCBusDeviceComponent),
        cv.Optional(CONF_SERIAL_NUMBER): number.number_schema(
            SerialNumberNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:barcode-scan"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_PARALLEL_SERIAL_NUMBER): number.number_schema(
            ParallelSerialNumberNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:barcode-scan"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_ADDRESS): number.number_schema(
            AddressNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),

        cv.Optional(CONF_VOLUME_HANDSET_DOOR_CALL): number.number_schema(
            VolumeHandsetDoorCallNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-high"
        ),
        cv.Optional(CONF_VOLUME_HANDSET_INTERNAL_CALL): number.number_schema(
            VolumeHandsetInternalCallNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-high"
        ),
        cv.Optional(CONF_VOLUME_RINGTONE): number.number_schema(
            VolumeRingtoneNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-high"
        ),

        cv.Optional(CONF_ADDRESS_DIVIDER): number.number_schema(
            AddressDividerNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_DOOR_READINESS_DURATION): number.number_schema(
            DoorReadinessDurationNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            device_class=DEVICE_CLASS_DURATION,
            unit_of_measurement=UNIT_SECOND,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_CALL_TIME_DURATION): number.number_schema(
            CallTimeDurationNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            device_class=DEVICE_CLASS_DURATION,
            unit_of_measurement=UNIT_SECOND,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_DOOR_OPENER_DURATION): number.number_schema(
            DoorOpenerDurationNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            device_class=DEVICE_CLASS_DURATION,
            unit_of_measurement=UNIT_SECOND,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_VAS_ADDRESS_DIVIDER): number.number_schema(
            VasAddressDividerNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_VIDEO_BRIGHTNESS): number.number_schema(
            VideoBrightnessNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:brightness-6"
        ),
        cv.Optional(CONF_VIDEO_CONTRAST): number.number_schema(
            VideoContrastNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:contrast-box"
        ),
        cv.Optional(CONF_VIDEO_HUE): number.number_schema(
            VideoHueNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:palette"
        ),
        cv.Optional(CONF_VIDEO_DURATION): number.number_schema(
            VideoDurationNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            device_class=DEVICE_CLASS_DURATION,
            unit_of_measurement=UNIT_SECOND,
            icon="mdi:timer"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_FUNCTION_BUTTON_SERIAL_NUMBER): number.number_schema(
            FunctionButtonSerialNumberNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:barcode-scan"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_PARALLEL_SERIAL_NUMBER_2): number.number_schema(
            ParallelSerialNumber2Number,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:barcode-scan"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_FUNCTION_BUTTON_LED_SERIAL_NUMBER): number.number_schema(
            FunctionButtonLedSerialNumberNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:barcode-scan"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_1): number.number_schema(
            FunctionButtonLedControlFunction1Number,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:led-on"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_2): number.number_schema(
            FunctionButtonLedControlFunction2Number,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:led-off"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_RING_DURATION): number.number_schema(
            RingDurationNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            device_class=DEVICE_CLASS_DURATION,
            unit_of_measurement=UNIT_MILLISECOND,
            icon="mdi:timer"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
        cv.Optional(CONF_VOLUME_SPEECH): number.number_schema(
            VolumeSpeechNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-high"
        ),
        cv.Optional(CONF_VOLUME_ACKNOWLEDGE_TONE): number.number_schema(
            VolumeAcknowledgeToneNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:volume-high"
        ),
    }
)


async def to_code(config):
    tc_bus_device_component = await cg.get_variable(config[CONF_TC_BUS_DEVICE_ID])

    if serial_number := config.get(CONF_SERIAL_NUMBER):
        n = await number.new_number(
            serial_number, min_value=0, max_value=1000000, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_serial_number_number(n))

    if parallel_serial_number := config.get(CONF_PARALLEL_SERIAL_NUMBER):
        n = await number.new_number(
            parallel_serial_number, min_value=0, max_value=1000000, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_parallel_serial_number_number(n))

    if address := config.get(CONF_ADDRESS):
        n = await number.new_number(
            address, min_value=0, max_value=63, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_address_number(n))

    if volume_handset_door_call := config.get(CONF_VOLUME_HANDSET_DOOR_CALL):
        n = await number.new_number(
            volume_handset_door_call, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_volume_handset_door_call_number(n))

    if volume_handset_internal_call := config.get(CONF_VOLUME_HANDSET_INTERNAL_CALL):
        n = await number.new_number(
            volume_handset_internal_call, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_volume_handset_internal_call_number(n))

    if volume_ringtone := config.get(CONF_VOLUME_RINGTONE):
        n = await number.new_number(
            volume_ringtone, min_value=0, max_value=8, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_volume_ringtone_number(n))

    if address_divider := config.get(CONF_ADDRESS_DIVIDER):
        n = await number.new_number(
            address_divider, min_value=0, max_value=63, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_address_divider_number(n))

    if door_readiness_duration := config.get(CONF_DOOR_READINESS_DURATION):
        n = await number.new_number(
            door_readiness_duration, min_value=0, max_value=120, step=8
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_readiness_duration_number(n))

    if call_time_duration := config.get(CONF_CALL_TIME_DURATION):
        n = await number.new_number(
            call_time_duration, min_value=0, max_value=120, step=8
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_call_time_duration_number(n))

    if door_opener_duration := config.get(CONF_DOOR_OPENER_DURATION):
        n = await number.new_number(
            door_opener_duration, min_value=0, max_value=15, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_door_opener_duration_number(n))

    if vas_address_divider := config.get(CONF_VAS_ADDRESS_DIVIDER):
        n = await number.new_number(
            vas_address_divider, min_value=0, max_value=63, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_vas_address_divider_number(n))

    if video_brightness := config.get(CONF_VIDEO_BRIGHTNESS):
        n = await number.new_number(
            video_brightness, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_brightness_number(n))

    if video_contrast := config.get(CONF_VIDEO_CONTRAST):
        n = await number.new_number(
            video_contrast, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_contrast_number(n))

    if video_hue := config.get(CONF_VIDEO_HUE):
        n = await number.new_number(
            video_hue, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_hue_number(n))

    if video_duration := config.get(CONF_VIDEO_DURATION):
        n = await number.new_number(
            video_duration, min_value=0, max_value=255, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_video_duration_number(n))

    if function_button_serial_number := config.get(CONF_FUNCTION_BUTTON_SERIAL_NUMBER):
        n = await number.new_number(
            function_button_serial_number, min_value=0, max_value=1048575, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_serial_number_number(n))

    if parallel_serial_number_2 := config.get(CONF_PARALLEL_SERIAL_NUMBER_2):
        n = await number.new_number(
            parallel_serial_number_2, min_value=0, max_value=1000000, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_parallel_serial_number_2_number(n))

    if function_button_led_serial_number := config.get(CONF_FUNCTION_BUTTON_LED_SERIAL_NUMBER):
        n = await number.new_number(
            function_button_led_serial_number, min_value=0, max_value=1048575, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_led_serial_number_number(n))

    if function_button_led_control_function_1 := config.get(CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_1):
        n = await number.new_number(
            function_button_led_control_function_1, min_value=0, max_value=255, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_led_control_function_1_number(n))

    if function_button_led_control_function_2 := config.get(CONF_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_2):
        n = await number.new_number(
            function_button_led_control_function_2, min_value=0, max_value=255, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_function_button_led_control_function_2_number(n))

    if ring_duration := config.get(CONF_RING_DURATION):
        n = await number.new_number(
            ring_duration, min_value=0, max_value=7500, step=500
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_ring_duration_number(n))

    if volume_speech := config.get(CONF_VOLUME_SPEECH):
        n = await number.new_number(
            volume_speech, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_volume_speech_number(n))

    if volume_acknowledge_tone := config.get(CONF_VOLUME_ACKNOWLEDGE_TONE):
        n = await number.new_number(
            volume_acknowledge_tone, min_value=0, max_value=7, step=1
        )
        await cg.register_parented(n, config[CONF_TC_BUS_DEVICE_ID])
        cg.add(tc_bus_device_component.set_volume_acknowledge_tone_number(n))