import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import CONF_ID, CONF_ICON, CONF_TYPE
from .. import siedle_in_home_bus_ns, SiedleInHomeBusDeviceComponent, CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID
from ...siedle_in_home_bus import TELEGRAM_TYPES

DeviceTelegramListenerBinarySensor = siedle_in_home_bus_ns.class_("DeviceTelegramListenerBinarySensor", binary_sensor.BinarySensor, cg.Component)

CONF_ADDRESS = "address"
CONF_NAME = "name"
CONF_AUTO_OFF = "auto_off"

DEPENDENCIES = ["siedle_in_home_bus_device"]

CONFIG_SCHEMA = binary_sensor.binary_sensor_schema(DeviceTelegramListenerBinarySensor).extend(
    {
        cv.GenerateID(): cv.declare_id(DeviceTelegramListenerBinarySensor),
        cv.GenerateID(CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID): cv.use_id(SiedleInHomeBusDeviceComponent),
        cv.Required(CONF_TYPE): cv.enum(TELEGRAM_TYPES, upper=False),
        # Address of the other device of the telegram (e.g. the door station), not set or 0xFF = any
        cv.Optional(CONF_ADDRESS): cv.templatable(cv.hex_uint8_t),
        cv.Optional(CONF_ICON, default="mdi:doorbell"): cv.icon,
        cv.Optional(CONF_NAME, default="Doorbell"): cv.string,
        cv.Optional(CONF_AUTO_OFF, default="3s"): cv.positive_time_period_milliseconds,
    }
)


async def to_code(config):
    device = await cg.get_variable(config[CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID])

    var = cg.new_Pvariable(config[CONF_ID])
    await binary_sensor.register_binary_sensor(var, config)

    cg.add(var.set_type(config[CONF_TYPE]))

    if CONF_ADDRESS in config:
        cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], [], cg.uint8)))

    cg.add(var.set_auto_reset(config[CONF_AUTO_OFF]))
    cg.add(device.register_listener(var))
