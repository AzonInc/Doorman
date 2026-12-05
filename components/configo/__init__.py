from esphome import automation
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

CONF_ON_RECEIVED = "on_received"
CONF_ON_SENT = "on_sent"
CONF_PRODUCT = "product"
CONF_SERIAL_NUMBER = "serial_number"

# Product codes as reported to the Configo Software
PRODUCTS = {
    "PC1-I": "00",
    "FBI1200": "01",
    "FBI1210": "10",
}

configo_ns = cg.esphome_ns.namespace("configo")
ConfigoComponent = configo_ns.class_("ConfigoComponent", cg.Component, SerialTransport)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(ConfigoComponent),
            cv.Optional(CONF_SERIAL_NUMBER, default=0x12345): cv.hex_int_range(
                min=0, max=0xFFFFF
            ),
            cv.Optional(CONF_PRODUCT, default="FBI1200"): cv.one_of(
                *PRODUCTS, upper=True
            ),
            cv.Optional(CONF_ON_RECEIVED): automation.validate_automation(single=True),
            cv.Optional(CONF_ON_SENT): automation.validate_automation(single=True),
        }
    )
    .extend(SERIAL_TRANSPORT_SCHEMA)
    .extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
)

FINAL_VALIDATE_SCHEMA = final_validate_serial_transport("configo")


async def to_code(config):
    cg.add_global(configo_ns.using)
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await setup_serial_transport(var, config)

    cg.add(var.set_serial_number(config[CONF_SERIAL_NUMBER]))
    cg.add(var.set_product(PRODUCTS[config[CONF_PRODUCT]]))

    if CONF_ON_RECEIVED in config:
        await automation.build_automation(
            var.get_received_trigger(), [], config[CONF_ON_RECEIVED]
        )

    if CONF_ON_SENT in config:
        await automation.build_automation(
            var.get_sent_trigger(), [], config[CONF_ON_SENT]
        )
