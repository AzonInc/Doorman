import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.const import CONF_ID, CONF_TYPE
from ..siedle_in_home_bus import (
    siedle_in_home_bus_ns,
    SiedleInHomeBusComponent,
    CONF_SIEDLE_IN_HOME_BUS_ID,
    TELEGRAM_TYPE,
    TELEGRAM_TYPES,
)

CODEOWNERS = ["@azoninc"]

AUTO_LOAD = ["siedle_in_home_bus"]
DEPENDENCIES = ["siedle_in_home_bus"]
MULTI_CONF = True

SiedleInHomeBusDeviceComponent = siedle_in_home_bus_ns.class_("SiedleInHomeBusDeviceComponent", cg.Component)

SiedleInHomeBusDeviceSendAction = siedle_in_home_bus_ns.class_(
    "SiedleInHomeBusDeviceSendAction", automation.Action, cg.Parented.template(SiedleInHomeBusDeviceComponent)
)
SiedleInHomeBusDeviceOpenDoorAction = siedle_in_home_bus_ns.class_(
    "SiedleInHomeBusDeviceOpenDoorAction", automation.Action, cg.Parented.template(SiedleInHomeBusDeviceComponent)
)

CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID = "siedle_in_home_bus_device_id"

CONF_BUS = "bus"
CONF_ADDRESS = "address"
CONF_DESTINATION = "destination"
CONF_DESTINATION_BUS = "destination_bus"

DEVICE_TYPES = ["indoor_station"]

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(SiedleInHomeBusDeviceComponent),
        cv.GenerateID(CONF_SIEDLE_IN_HOME_BUS_ID): cv.use_id(SiedleInHomeBusComponent),
        cv.Optional(CONF_TYPE, default="indoor_station"): cv.one_of(*DEVICE_TYPES, lower=True),
        # Bus (line) the device is connected to
        cv.Optional(CONF_BUS, default=0x08): cv.hex_int_range(max=15),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    bus = await cg.get_variable(config[CONF_SIEDLE_IN_HOME_BUS_ID])
    cg.add(var.set_siedle_in_home_bus(bus))
    cg.add(var.set_internal_id(str(config[CONF_ID])))
    cg.add(var.set_bus(config[CONF_BUS]))


SIEDLE_DEVICE_SEND_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.use_id(SiedleInHomeBusDeviceComponent),
        cv.Required(CONF_TYPE): cv.templatable(cv.enum(TELEGRAM_TYPES, upper=False)),
        # The source is the address of the device
        cv.Required(CONF_DESTINATION): cv.templatable(cv.hex_uint8_t),
        # Not set = bus of the device
        cv.Optional(CONF_DESTINATION_BUS): cv.templatable(cv.hex_uint8_t),
    }
)


@automation.register_action(
    "siedle_in_home_bus_device.send",
    SiedleInHomeBusDeviceSendAction,
    SIEDLE_DEVICE_SEND_SCHEMA,
    synchronous=True,
)
async def siedle_in_home_bus_device_send_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])

    cg.add(var.set_type(await cg.templatable(config[CONF_TYPE], args, TELEGRAM_TYPE)))
    cg.add(var.set_destination(await cg.templatable(config[CONF_DESTINATION], args, cg.uint8)))

    if CONF_DESTINATION_BUS in config:
        cg.add(var.set_destination_bus(await cg.templatable(config[CONF_DESTINATION_BUS], args, cg.uint8)))

    return var


@automation.register_action(
    "siedle_in_home_bus_device.open_door",
    SiedleInHomeBusDeviceOpenDoorAction,
    cv.Schema(
        {
            cv.GenerateID(): cv.use_id(SiedleInHomeBusDeviceComponent),
            # Address of the outdoor station
            cv.Required(CONF_ADDRESS): cv.templatable(cv.hex_uint8_t),
        }
    ),
    synchronous=True,
)
async def siedle_in_home_bus_device_open_door_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])
    cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], args, cg.uint8)))
    return var
