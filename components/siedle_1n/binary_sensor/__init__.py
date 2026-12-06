import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import CONF_TYPE
from .. import siedle_1n_ns, Siedle1nComponent, CONF_SIEDLE_1N_ID

DEPENDENCIES = ["siedle_1n"]

LineStateBinarySensor = siedle_1n_ns.class_(
    "LineStateBinarySensor", binary_sensor.BinarySensor, cg.Component
)

CONF_AUTO_OFF = "auto_off"

SensorType = siedle_1n_ns.enum("SensorType")
SENSOR_TYPES = {
    # On while the bell button of the door station is pressed
    "door_call": SensorType.SENSOR_TYPE_DOOR_CALL,
    # On from the door call until the system is idle again
    "call_active": SensorType.SENSOR_TYPE_CALL_ACTIVE,
    # On while the line is connected
    "connected": SensorType.SENSOR_TYPE_CONNECTED,
}

CONFIG_SCHEMA = (
    binary_sensor.binary_sensor_schema(LineStateBinarySensor)
    .extend(
        {
            cv.GenerateID(CONF_SIEDLE_1N_ID): cv.use_id(Siedle1nComponent),
            cv.Required(CONF_TYPE): cv.enum(SENSOR_TYPES, lower=True),
            # Turn off after this time, even if the state is still present (0s = follow the state)
            cv.Optional(CONF_AUTO_OFF, default="0s"): cv.positive_time_period_milliseconds,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await binary_sensor.new_binary_sensor(config)
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SIEDLE_1N_ID])
    cg.add(var.set_type(config[CONF_TYPE]))
    cg.add(var.set_auto_off(config[CONF_AUTO_OFF]))
