import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation, pins
from esphome.const import CONF_ID, CONF_PIN, CONF_TRIGGER_ID

CODEOWNERS = ["@azoninc"]
MULTI_CONF = False

siedle_1n_ns = cg.esphome_ns.namespace("siedle_1n")
Siedle1nComponent = siedle_1n_ns.class_("Siedle1nComponent", cg.PollingComponent)

DoorCallTrigger = siedle_1n_ns.class_("DoorCallTrigger", automation.Trigger.template())

CONF_SIEDLE_1N_ID = "siedle_1n_id"

CONF_DEBOUNCE_SAMPLES = "debounce_samples"

CONF_ON_DOOR_CALL = "on_door_call"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(Siedle1nComponent),
        # Input of the call line detection (terminal 7 against terminal 1).
        # Active while the bell button of the door station is pressed.
        cv.Required(CONF_PIN): pins.gpio_input_pin_schema,
        # Samples in a row that are needed for a state change
        cv.Optional(CONF_DEBOUNCE_SAMPLES, default=3): cv.int_range(min=1, max=50),
        cv.Optional(CONF_ON_DOOR_CALL): automation.validate_automation(
            {
                cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(DoorCallTrigger),
            }
        ),
    }
).extend(cv.polling_component_schema("10ms"))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    pin = await cg.gpio_pin_expression(config[CONF_PIN])
    cg.add(var.set_pin(pin))
    cg.add(var.set_debounce_samples(config[CONF_DEBOUNCE_SAMPLES]))

    for conf in config.get(CONF_ON_DOOR_CALL, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trigger, [], conf)
