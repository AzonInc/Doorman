import esphome.codegen as cg
from esphome.components import number
from esphome.components.number import NUMBER_MODES
import esphome.config_validation as cv
from esphome.const import (
    ENTITY_CATEGORY_CONFIG,
    CONF_MODE,
)
from .. import CONF_SCS_BUS_DEVICE_ID, SCSBusDeviceComponent, scs_bus_ns

DEPENDENCIES = ["scs_bus_device"]

DeviceAddressNumber = scs_bus_ns.class_("DeviceAddressNumber", number.Number, cg.Component)

CONF_ADDRESS = "address"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_SCS_BUS_DEVICE_ID): cv.use_id(SCSBusDeviceComponent),
        cv.Optional(CONF_ADDRESS): number.number_schema(
            DeviceAddressNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
    }
)


async def to_code(config):
    scs_bus_device = await cg.get_variable(config[CONF_SCS_BUS_DEVICE_ID])

    # 65535 (0xFFFF) = not set
    if address := config.get(CONF_ADDRESS):
        n = await number.new_number(
            address, min_value=0, max_value=65535, step=1
        )
        await cg.register_parented(n, config[CONF_SCS_BUS_DEVICE_ID])
        cg.add(scs_bus_device.set_address_number(n))
