import esphome.codegen as cg
import esphome.config_validation as cv
import esphome.final_validate as fv
from esphome.components import uart
from esphome.components.esp32 import VARIANT_ESP32S3, get_esp32_variant
from esphome.components.logger import USB_CDC
from esphome.const import (
    CONF_BAUD_RATE,
    CONF_HARDWARE_UART,
    CONF_LOGGER,
    CONF_UART_ID,
)

from . import CONF_TC_BUS_ID, TCBusComponent, tc_bus_ns

SerialTransport = tc_bus_ns.class_("SerialTransport")

SERIAL_TRANSPORT_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_TC_BUS_ID): cv.use_id(TCBusComponent),
        cv.Optional(CONF_UART_ID): cv.use_id(uart.UARTComponent),
    }
)

# Components which read from the logger port. Every byte only reaches one of them.
LOGGER_PORT_READERS = ("configo", "improv_serial", "tc_bus_serial")


def final_validate_serial_transport(name):
    validate_uart = uart.final_validate_device_schema(
        name, require_tx=True, require_rx=True
    )

    def validate(config):
        if CONF_UART_ID in config:
            validate_uart(config)
            return config

        full_config = fv.full_config.get()

        logger_config = full_config[CONF_LOGGER]
        if logger_config[CONF_BAUD_RATE] == 0:
            raise cv.Invalid(f"{name} requires the logger baud_rate to be not 0")
        if (
            logger_config[CONF_HARDWARE_UART] == USB_CDC
            and get_esp32_variant() == VARIANT_ESP32S3
        ):
            raise cv.Invalid(
                f"{name} does not support the selected logger hardware_uart"
            )

        for other in LOGGER_PORT_READERS:
            if other == name or other not in full_config:
                continue
            if CONF_UART_ID not in (full_config[other] or {}):
                raise cv.Invalid(
                    f"{name} and {other} cannot share the logger port. "
                    f"Remove {other} or set {CONF_UART_ID} for one of them."
                )

        return config

    return validate


async def setup_serial_transport(var, config):
    cg.add_define("USE_TC_BUS_SERIAL_TRANSPORT")

    tc_bus_component = await cg.get_variable(config[CONF_TC_BUS_ID])
    cg.add(var.set_base_component(tc_bus_component))

    if CONF_UART_ID in config:
        cg.add_define("USE_TC_BUS_SERIAL_UART")
        uart_component = await cg.get_variable(config[CONF_UART_ID])
        cg.add(var.set_uart(uart_component))
