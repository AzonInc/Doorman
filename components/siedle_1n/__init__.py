import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation, pins
from esphome.components.adc.sensor import ADCSensor
from esphome.const import CONF_ID, CONF_PIN, CONF_TRIGGER_ID

CODEOWNERS = ["@azoninc"]
MULTI_CONF = False

siedle_1n_ns = cg.esphome_ns.namespace("siedle_1n")
Siedle1nComponent = siedle_1n_ns.class_("Siedle1nComponent", cg.PollingComponent)

DoorCallTrigger = siedle_1n_ns.class_("DoorCallTrigger", automation.Trigger.template())

CONF_SIEDLE_1N_ID = "siedle_1n_id"

CONF_ADC_ID = "adc_id"
CONF_VOLTAGE_MULTIPLIER = "voltage_multiplier"
CONF_VOLTAGE_OFFSET = "voltage_offset"
CONF_IDLE_VOLTAGE = "idle_voltage"
CONF_CALL_VOLTAGE = "call_voltage"
CONF_DEBOUNCE_SAMPLES = "debounce_samples"
CONF_HOLD_TIME = "hold_time"

CONF_ON_DOOR_CALL = "on_door_call"


def _validate_thresholds(config):
    if CONF_ADC_ID in config and config[CONF_CALL_VOLTAGE] <= config[CONF_IDLE_VOLTAGE]:
        raise cv.Invalid(f"{CONF_CALL_VOLTAGE} must be greater than {CONF_IDLE_VOLTAGE}")
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(Siedle1nComponent),
            # Digital input of a call line detection circuit (terminal 7 against terminal 1).
            # Active while the bell button of the door station is pressed.
            cv.Optional(CONF_PIN): pins.gpio_input_pin_schema,
            # Alternatively the line voltage is sampled with an ADC sensor and compared
            # with the thresholds below. The raw ADC voltage is converted to the line
            # voltage with multiplier and offset, like the filters of the sensor.
            cv.Optional(CONF_ADC_ID): cv.use_id(ADCSensor),
            cv.Optional(CONF_VOLTAGE_MULTIPLIER, default=1.0): cv.float_,
            cv.Optional(CONF_VOLTAGE_OFFSET, default=0.0): cv.float_,
            # Below idle_voltage the line is idle, above call_voltage a door call is
            # signalled, in between the previous state is kept (hysteresis).
            cv.Optional(CONF_IDLE_VOLTAGE, default="19.5V"): cv.voltage,
            cv.Optional(CONF_CALL_VOLTAGE, default="21.5V"): cv.voltage,
            # Samples in a row that are needed for a state change
            cv.Optional(CONF_DEBOUNCE_SAMPLES, default=3): cv.int_range(min=1, max=50),
            # For call signals that pulsate, like the 12 V AC call of Siedle 6+n: the door
            # call ends only after no call level was sampled for this time. 0 = off.
            cv.Optional(CONF_HOLD_TIME, default="0ms"): cv.positive_time_period_milliseconds,
            cv.Optional(CONF_ON_DOOR_CALL): automation.validate_automation(
                {
                    cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(DoorCallTrigger),
                }
            ),
        }
    ).extend(cv.polling_component_schema("10ms")),
    cv.has_exactly_one_key(CONF_PIN, CONF_ADC_ID),
    _validate_thresholds,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    if CONF_PIN in config:
        pin = await cg.gpio_pin_expression(config[CONF_PIN])
        cg.add(var.set_pin(pin))

    if CONF_ADC_ID in config:
        cg.add_define("USE_SIEDLE_1N_ADC")
        adc_sensor = await cg.get_variable(config[CONF_ADC_ID])
        cg.add(var.set_adc(adc_sensor))
        cg.add(var.set_voltage_multiplier(config[CONF_VOLTAGE_MULTIPLIER]))
        cg.add(var.set_voltage_offset(config[CONF_VOLTAGE_OFFSET]))
        cg.add(var.set_idle_voltage(config[CONF_IDLE_VOLTAGE]))
        cg.add(var.set_call_voltage(config[CONF_CALL_VOLTAGE]))

    cg.add(var.set_debounce_samples(config[CONF_DEBOUNCE_SAMPLES]))
    cg.add(var.set_hold_time(config[CONF_HOLD_TIME]))

    for conf in config.get(CONF_ON_DOOR_CALL, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trigger, [], conf)
