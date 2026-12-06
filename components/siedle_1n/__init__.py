import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import voltage_sampler
from esphome.const import CONF_ID, CONF_SENSOR, CONF_TRIGGER_ID

CODEOWNERS = ["@azoninc"]
AUTO_LOAD = ["voltage_sampler"]
MULTI_CONF = False

siedle_1n_ns = cg.esphome_ns.namespace("siedle_1n")
Siedle1nComponent = siedle_1n_ns.class_("Siedle1nComponent", cg.PollingComponent)

DoorCallTrigger = siedle_1n_ns.class_("DoorCallTrigger", automation.Trigger.template())
CallEndTrigger = siedle_1n_ns.class_("CallEndTrigger", automation.Trigger.template())

CONF_SIEDLE_1N_ID = "siedle_1n_id"

CONF_VOLTAGE_MULTIPLIER = "voltage_multiplier"
CONF_VOLTAGE_OFFSET = "voltage_offset"
CONF_CALL_VOLTAGE = "call_voltage"
CONF_BUSY_VOLTAGE = "busy_voltage"
CONF_MIN_VOLTAGE = "min_voltage"
CONF_DEBOUNCE_SAMPLES = "debounce_samples"

CONF_ON_DOOR_CALL = "on_door_call"
CONF_ON_CALL_END = "on_call_end"


def validate_thresholds(config):
    if not config[CONF_MIN_VOLTAGE] < config[CONF_BUSY_VOLTAGE] < config[CONF_CALL_VOLTAGE]:
        raise cv.Invalid("The voltages must be in the order min_voltage < busy_voltage < call_voltage.")
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(Siedle1nComponent),
            # ADC sensor that measures the line (terminal 7 against terminal 1)
            cv.Required(CONF_SENSOR): cv.use_id(voltage_sampler.VoltageSampler),
            # Line voltage = ADC voltage * voltage_multiplier + voltage_offset
            cv.Optional(CONF_VOLTAGE_MULTIPLIER, default=1.0): cv.float_,
            cv.Optional(CONF_VOLTAGE_OFFSET, default=0.0): cv.float_,
            # At or above this voltage the bell button of the door station is pressed (idle 18 V, call 24 V)
            cv.Optional(CONF_CALL_VOLTAGE, default="21.5V"): cv.voltage,
            # At or below this voltage a call is active (around 15 V)
            cv.Optional(CONF_BUSY_VOLTAGE, default="16.5V"): cv.voltage,
            # Below this voltage the line is not connected
            cv.Optional(CONF_MIN_VOLTAGE, default="5V"): cv.voltage,
            # Samples in a row that are needed for a state change
            cv.Optional(CONF_DEBOUNCE_SAMPLES, default=2): cv.int_range(min=1, max=20),
            cv.Optional(CONF_ON_DOOR_CALL): automation.validate_automation(
                {
                    cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(DoorCallTrigger),
                }
            ),
            cv.Optional(CONF_ON_CALL_END): automation.validate_automation(
                {
                    cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(CallEndTrigger),
                }
            ),
        }
    ).extend(cv.polling_component_schema("50ms")),
    validate_thresholds,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    sens = await cg.get_variable(config[CONF_SENSOR])
    cg.add(var.set_source(sens))
    cg.add(var.set_voltage_multiplier(config[CONF_VOLTAGE_MULTIPLIER]))
    cg.add(var.set_voltage_offset(config[CONF_VOLTAGE_OFFSET]))
    cg.add(var.set_call_voltage(config[CONF_CALL_VOLTAGE]))
    cg.add(var.set_busy_voltage(config[CONF_BUSY_VOLTAGE]))
    cg.add(var.set_min_voltage(config[CONF_MIN_VOLTAGE]))
    cg.add(var.set_debounce_samples(config[CONF_DEBOUNCE_SAMPLES]))

    for conf in config.get(CONF_ON_DOOR_CALL, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trigger, [], conf)

    for conf in config.get(CONF_ON_CALL_END, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trigger, [], conf)
