import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.const import CONF_ID, CONF_TYPE
from ..scs_bus import scs_bus_ns, SCSBusComponent, CONF_SCS_BUS_ID, TELEGRAM_TYPE, TELEGRAM_TYPES

CODEOWNERS = ["@azoninc"]

AUTO_LOAD = ["scs_bus"]
DEPENDENCIES = ["scs_bus"]
MULTI_CONF = True

SCSBusDeviceComponent = scs_bus_ns.class_("SCSBusDeviceComponent", cg.Component)

SCSBusDeviceSendAction = scs_bus_ns.class_(
    "SCSBusDeviceSendAction", automation.Action, cg.Parented.template(SCSBusDeviceComponent)
)
SCSBusDeviceOpenDoorAction = scs_bus_ns.class_(
    "SCSBusDeviceOpenDoorAction", automation.Action, cg.Parented.template(SCSBusDeviceComponent)
)

CONF_SCS_BUS_DEVICE_ID = "scs_bus_device_id"

CONF_ADDRESS = "address"
CONF_PAYLOAD = "payload"

DEVICE_TYPES = ["indoor_station"]

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(SCSBusDeviceComponent),
        cv.GenerateID(CONF_SCS_BUS_ID): cv.use_id(SCSBusComponent),
        cv.Optional(CONF_TYPE, default="indoor_station"): cv.one_of(*DEVICE_TYPES, lower=True),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    scs_bus = await cg.get_variable(config[CONF_SCS_BUS_ID])
    cg.add(var.set_scs_bus(scs_bus))
    cg.add(var.set_internal_id(str(config[CONF_ID])))


SCS_BUS_DEVICE_SEND_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.use_id(SCSBusDeviceComponent),
        cv.Required(CONF_TYPE): cv.templatable(cv.enum(TELEGRAM_TYPES, upper=False)),
        # Not set = address of the device
        cv.Optional(CONF_ADDRESS): cv.templatable(cv.hex_uint16_t),
        cv.Optional(CONF_PAYLOAD): cv.templatable(cv.hex_uint8_t),
    }
)


@automation.register_action(
    "scs_bus_device.send",
    SCSBusDeviceSendAction,
    SCS_BUS_DEVICE_SEND_SCHEMA,
    synchronous=True,
)
async def scs_bus_device_send_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])

    cg.add(var.set_type(await cg.templatable(config[CONF_TYPE], args, TELEGRAM_TYPE)))

    if CONF_ADDRESS in config:
        cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], args, cg.uint16)))

    if CONF_PAYLOAD in config:
        cg.add(var.set_payload(await cg.templatable(config[CONF_PAYLOAD], args, cg.uint8)))

    return var


@automation.register_action(
    "scs_bus_device.open_door",
    SCSBusDeviceOpenDoorAction,
    cv.Schema(
        {
            cv.GenerateID(): cv.use_id(SCSBusDeviceComponent),
            # Address of the outdoor station
            cv.Required(CONF_ADDRESS): cv.templatable(cv.hex_uint16_t),
        }
    ),
    synchronous=True,
)
async def scs_bus_device_open_door_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])
    cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], args, cg.uint16)))
    return var
