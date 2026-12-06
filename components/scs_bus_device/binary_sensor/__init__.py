import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import CONF_ID, CONF_ICON, CONF_TYPE
from .. import scs_bus_ns, SCSBusDeviceComponent, CONF_SCS_BUS_DEVICE_ID
from ...scs_bus import TELEGRAM_TYPES

DeviceTelegramListenerBinarySensor = scs_bus_ns.class_("DeviceTelegramListenerBinarySensor", binary_sensor.BinarySensor, cg.Component)

CONF_ADDRESS = "address"
CONF_PAYLOAD = "payload"
CONF_NAME = "name"
CONF_AUTO_OFF = "auto_off"

DEPENDENCIES = ["scs_bus_device"]

CONFIG_SCHEMA = binary_sensor.binary_sensor_schema(DeviceTelegramListenerBinarySensor).extend(
    {
        cv.GenerateID(): cv.declare_id(DeviceTelegramListenerBinarySensor),
        cv.GenerateID(CONF_SCS_BUS_DEVICE_ID): cv.use_id(SCSBusDeviceComponent),
        cv.Required(CONF_TYPE): cv.enum(TELEGRAM_TYPES, upper=False),
        # Not set = address of the device, 0xFFFF = any
        cv.Optional(CONF_ADDRESS): cv.templatable(cv.hex_uint16_t),
        cv.Optional(CONF_PAYLOAD): cv.templatable(cv.hex_uint8_t),
        cv.Optional(CONF_ICON, default="mdi:doorbell"): cv.icon,
        cv.Optional(CONF_NAME, default="Doorbell"): cv.string,
        cv.Optional(CONF_AUTO_OFF, default="3s"): cv.positive_time_period_milliseconds,
    }
)


async def to_code(config):
    scs_bus_device = await cg.get_variable(config[CONF_SCS_BUS_DEVICE_ID])

    var = cg.new_Pvariable(config[CONF_ID])
    await binary_sensor.register_binary_sensor(var, config)

    cg.add(var.set_type(config[CONF_TYPE]))

    if CONF_ADDRESS in config:
        cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], [], cg.uint16)))

    if CONF_PAYLOAD in config:
        cg.add(var.set_payload(await cg.templatable(config[CONF_PAYLOAD], [], cg.uint8)))

    cg.add(var.set_auto_reset(config[CONF_AUTO_OFF]))
    cg.add(scs_bus_device.register_listener(var))
