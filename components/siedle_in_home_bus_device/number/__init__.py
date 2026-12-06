import esphome.codegen as cg
from esphome.components import number
from esphome.components.number import NUMBER_MODES
import esphome.config_validation as cv
from esphome.const import (
    ENTITY_CATEGORY_CONFIG,
    CONF_MODE,
)
from .. import CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID, SiedleInHomeBusDeviceComponent, siedle_in_home_bus_ns

DEPENDENCIES = ["siedle_in_home_bus_device"]

DeviceAddressNumber = siedle_in_home_bus_ns.class_("DeviceAddressNumber", number.Number, cg.Component)

CONF_ADDRESS = "address"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID): cv.use_id(SiedleInHomeBusDeviceComponent),
        cv.Optional(CONF_ADDRESS): number.number_schema(
            DeviceAddressNumber,
            entity_category=ENTITY_CATEGORY_CONFIG,
            icon="mdi:numeric"
        ).extend({ cv.Optional(CONF_MODE, default="BOX"): cv.enum(NUMBER_MODES, upper=True), }),
    }
)


async def to_code(config):
    siedle_in_home_bus_device = await cg.get_variable(config[CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID])

    # Addresses are 0-31, 255 (0xFF) = not set
    if address := config.get(CONF_ADDRESS):
        n = await number.new_number(
            address, min_value=0, max_value=255, step=1
        )
        await cg.register_parented(n, config[CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID])
        cg.add(siedle_in_home_bus_device.set_address_number(n))
