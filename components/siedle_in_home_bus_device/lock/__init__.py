import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import lock
from .. import siedle_in_home_bus_ns, SiedleInHomeBusDeviceComponent, CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID

DoorLock = siedle_in_home_bus_ns.class_("DoorLock", lock.Lock, cg.Component)

CONF_AUTO_LOCK = "auto_lock"

DEPENDENCIES = ["siedle_in_home_bus_device"]

CONFIG_SCHEMA = lock.lock_schema(DoorLock, icon="mdi:door").extend(
    {
        cv.GenerateID(CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID): cv.use_id(SiedleInHomeBusDeviceComponent),
        # Time until the lock is shown as locked again
        cv.Optional(CONF_AUTO_LOCK, default="5s"): cv.positive_time_period_milliseconds,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = await lock.new_lock(config)
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SIEDLE_IN_HOME_BUS_DEVICE_ID])
    cg.add(var.set_auto_lock(config[CONF_AUTO_LOCK]))
