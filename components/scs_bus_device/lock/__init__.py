import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import lock
from esphome.const import CONF_TRIGGER_ID
from .. import scs_bus_ns, SCSBusDeviceComponent, CONF_SCS_BUS_DEVICE_ID

DoorLock = scs_bus_ns.class_("DoorLock", lock.Lock, cg.Component)

BeforeUnlockTrigger = scs_bus_ns.class_("BeforeUnlockTrigger", automation.Trigger.template())
AfterUnlockTrigger = scs_bus_ns.class_("AfterUnlockTrigger", automation.Trigger.template())
LockTrigger = scs_bus_ns.class_("LockTrigger", automation.Trigger.template())

CONF_ADDRESS = "address"
CONF_AUTO_LOCK = "auto_lock"

CONF_ON_BEFORE_UNLOCK = "before_unlock_action"
CONF_ON_AFTER_UNLOCK = "after_unlock_action"
CONF_ON_LOCK = "lock_action"

DEPENDENCIES = ["scs_bus_device"]

CONFIG_SCHEMA = lock.lock_schema(DoorLock, icon="mdi:door").extend(
    {
        cv.GenerateID(CONF_SCS_BUS_DEVICE_ID): cv.use_id(SCSBusDeviceComponent),
        # Address of the outdoor station this lock opens
        cv.Required(CONF_ADDRESS): cv.templatable(cv.hex_uint16_t),
        # Time until the lock is shown as locked again
        cv.Optional(CONF_AUTO_LOCK, default="5s"): cv.positive_time_period_milliseconds,
        cv.Optional(CONF_ON_BEFORE_UNLOCK): automation.validate_automation(
        {
            cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(BeforeUnlockTrigger),
        }),
        cv.Optional(CONF_ON_AFTER_UNLOCK): automation.validate_automation(
        {
            cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(AfterUnlockTrigger),
        }),
        cv.Optional(CONF_ON_LOCK): automation.validate_automation(
        {
            cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(LockTrigger),
        }),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = await lock.new_lock(config)
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SCS_BUS_DEVICE_ID])
    cg.add(var.set_auto_lock(config[CONF_AUTO_LOCK]))
    cg.add(var.set_address(await cg.templatable(config[CONF_ADDRESS], [], cg.uint16)))

    for conf_key in (CONF_ON_BEFORE_UNLOCK, CONF_ON_AFTER_UNLOCK, CONF_ON_LOCK):
        for conf in config.get(conf_key, []):
            trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
            await automation.build_automation(trigger, [], conf)
