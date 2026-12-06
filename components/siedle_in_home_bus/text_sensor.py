import esphome.codegen as cg
from esphome.components import text_sensor
import esphome.config_validation as cv
from esphome.const import (
    ENTITY_CATEGORY_DIAGNOSTIC,
)
from . import CONF_SIEDLE_IN_HOME_BUS_ID, SiedleInHomeBusComponent

DEPENDENCIES = ["siedle_in_home_bus"]

CONF_BUS_MESSAGE = "bus_message"

CONFIG_SCHEMA = {
    cv.GenerateID(CONF_SIEDLE_IN_HOME_BUS_ID): cv.use_id(SiedleInHomeBusComponent),
    cv.Optional(CONF_BUS_MESSAGE): text_sensor.text_sensor_schema(
        entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        icon="mdi:console-network",
    ),
}

async def to_code(config):
    siedle_component = await cg.get_variable(config[CONF_SIEDLE_IN_HOME_BUS_ID])

    if bus_message := config.get(CONF_BUS_MESSAGE):
        sens = await text_sensor.new_text_sensor(bus_message)
        cg.add(siedle_component.set_bus_message_text_sensor(sens))
