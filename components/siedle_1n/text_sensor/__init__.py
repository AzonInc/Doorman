import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from esphome.const import ENTITY_CATEGORY_DIAGNOSTIC
from .. import siedle_1n_ns, Siedle1nComponent, CONF_SIEDLE_1N_ID

DEPENDENCIES = ["siedle_1n"]

LineStateTextSensor = siedle_1n_ns.class_(
    "LineStateTextSensor", text_sensor.TextSensor, cg.Component
)

# Publishes the line state: not_connected, idle, door_call or call_active
CONFIG_SCHEMA = (
    text_sensor.text_sensor_schema(
        LineStateTextSensor,
        entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        icon="mdi:console-network",
    )
    .extend(
        {
            cv.GenerateID(CONF_SIEDLE_1N_ID): cv.use_id(Siedle1nComponent),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await text_sensor.new_text_sensor(config)
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SIEDLE_1N_ID])
