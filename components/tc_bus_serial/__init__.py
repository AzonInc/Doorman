import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

from ..tc_bus.serial_transport import (
    SERIAL_TRANSPORT_SCHEMA,
    SerialTransport,
    final_validate_serial_transport,
    setup_serial_transport,
)

CODEOWNERS = ["@azoninc"]
DEPENDENCIES = ["logger", "tc_bus"]

MULTI_CONF = False

tc_bus_serial_ns = cg.esphome_ns.namespace("tc_bus_serial")
TCBusSerialComponent = tc_bus_serial_ns.class_(
    "TCBusSerialComponent", cg.Component, SerialTransport
)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(TCBusSerialComponent),
        }
    )
    .extend(SERIAL_TRANSPORT_SCHEMA)
    .extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
)

FINAL_VALIDATE_SCHEMA = final_validate_serial_transport("tc_bus_serial")


async def to_code(config):
    cg.add_global(tc_bus_serial_ns.using)
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await setup_serial_transport(var, config)
