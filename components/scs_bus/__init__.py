import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import pins, automation
from esphome.const import CONF_ID, CONF_TRIGGER_ID, CONF_TYPE

CODEOWNERS = ["@azoninc"]

DEPENDENCIES = []
MULTI_CONF = False

scs_bus_ns = cg.esphome_ns.namespace("scs_bus")
SCSBusComponent = scs_bus_ns.class_("SCSBusComponent", cg.Component)

SCSBusSendAction = scs_bus_ns.class_(
    "SCSBusSendAction", automation.Action, cg.Parented.template(SCSBusComponent)
)

TelegramData = scs_bus_ns.struct("TelegramData")

ReceivedTelegramTrigger = scs_bus_ns.class_("ReceivedTelegramTrigger", automation.Trigger.template())

TELEGRAM_TYPE = scs_bus_ns.enum("TelegramType")
TELEGRAM_TYPES = {
    "unknown": TELEGRAM_TYPE.TELEGRAM_TYPE_UNKNOWN,
    "door_call": TELEGRAM_TYPE.TELEGRAM_TYPE_DOOR_CALL,
    "video_call": TELEGRAM_TYPE.TELEGRAM_TYPE_VIDEO_CALL,
    "open_door": TELEGRAM_TYPE.TELEGRAM_TYPE_OPEN_DOOR,
    "open_door_release": TELEGRAM_TYPE.TELEGRAM_TYPE_OPEN_DOOR_RELEASE,
    "open_door_during_call": TELEGRAM_TYPE.TELEGRAM_TYPE_OPEN_DOOR_DURING_CALL,
    "video": TELEGRAM_TYPE.TELEGRAM_TYPE_VIDEO,
    "video_release": TELEGRAM_TYPE.TELEGRAM_TYPE_VIDEO_RELEASE,
    "handshake": TELEGRAM_TYPE.TELEGRAM_TYPE_HANDSHAKE,
    "session_start": TELEGRAM_TYPE.TELEGRAM_TYPE_SESSION_START,
    "session_established": TELEGRAM_TYPE.TELEGRAM_TYPE_SESSION_ESTABLISHED,
    "start_talking": TELEGRAM_TYPE.TELEGRAM_TYPE_START_TALKING,
    "stop_talking": TELEGRAM_TYPE.TELEGRAM_TYPE_STOP_TALKING,
    "favourite": TELEGRAM_TYPE.TELEGRAM_TYPE_FAVOURITE,
}

CONF_SCS_BUS_ID = "scs_bus_id"

CONF_RX_PIN = "rx_pin"
CONF_TX_PIN = "tx_pin"

CONF_TELEGRAM = "telegram"
CONF_ADDRESS = "address"
CONF_PAYLOAD = "payload"
CONF_REPEAT = "repeat"

CONF_REPEAT_INTERVAL = "repeat_interval"
CONF_BUS_IDLE_TIME = "bus_idle_time"
CONF_PULSE_WIDTH = "pulse_width"
CONF_REPEAT_FILTER = "repeat_filter"

CONF_ON_TELEGRAM = "on_telegram"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(SCSBusComponent),
        # Doorman core board 2.3.x: comparator U5 output, low during a bus pulse
        cv.Optional(CONF_RX_PIN, default={"number": 12, "inverted": True}): pins.internal_gpio_input_pin_schema,
        # Doorman core board 2.3.x: Q4 IRLML0040 + 100 R, high = bus loaded
        cv.Optional(CONF_TX_PIN, default=38): pins.internal_gpio_output_pin_schema,
        # Door entry systems send every frame 3x, ~10.8 ms apart
        cv.Optional(CONF_REPEAT, default=3): cv.int_range(min=1, max=10),
        cv.Optional(CONF_REPEAT_INTERVAL, default="10800us"): cv.positive_time_period_microseconds,
        cv.Optional(CONF_BUS_IDLE_TIME, default="4ms"): cv.positive_time_period_microseconds,
        cv.Optional(CONF_PULSE_WIDTH, default="34us"): cv.All(
            cv.positive_time_period_microseconds,
            cv.Range(min=cv.TimePeriod(microseconds=10), max=cv.TimePeriod(microseconds=80)),
        ),
        # Report the same telegram only once within this time (0 = off)
        cv.Optional(CONF_REPEAT_FILTER, default="100ms"): cv.positive_time_period_milliseconds,
        cv.Optional(CONF_ON_TELEGRAM): automation.validate_automation(
            {
                cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(ReceivedTelegramTrigger),
            }
        ),
    }
).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    cg.add_global(scs_bus_ns.using)
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    rx_pin = await cg.gpio_pin_expression(config[CONF_RX_PIN])
    cg.add(var.set_rx_pin(rx_pin))

    tx_pin = await cg.gpio_pin_expression(config[CONF_TX_PIN])
    cg.add(var.set_tx_pin(tx_pin))

    cg.add(var.set_repeat(config[CONF_REPEAT]))
    cg.add(var.set_repeat_interval(config[CONF_REPEAT_INTERVAL].total_microseconds))
    cg.add(var.set_bus_idle_time(config[CONF_BUS_IDLE_TIME].total_microseconds))
    cg.add(var.set_pulse_width(config[CONF_PULSE_WIDTH].total_microseconds))
    cg.add(var.set_repeat_filter(config[CONF_REPEAT_FILTER].total_milliseconds))

    if CONF_ON_TELEGRAM in config:
        cg.add_define("USE_SCS_BUS_RECEIVED_TELEGRAM_CALLBACK")
        for conf in config.get(CONF_ON_TELEGRAM, []):
            trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
            await automation.build_automation(trigger, [(TelegramData, "x")], conf)

def validate(config):
    config = config.copy()

    has_telegram = CONF_TELEGRAM in config
    has_type = CONF_TYPE in config

    if has_telegram and (has_type or CONF_ADDRESS in config or CONF_PAYLOAD in config):
        raise cv.Invalid("You can either set TELEGRAM or TYPE, ADDRESS and PAYLOAD.")

    if not has_telegram and not has_type:
        raise cv.Invalid("Either 'telegram' or 'type' must be set.")

    if has_type and CONF_ADDRESS not in config:
        raise cv.Invalid("'address' is required when sending by 'type'.")

    return config

SCS_BUS_SEND_SCHEMA = cv.All(
    cv.Schema(
    {
        cv.GenerateID(): cv.use_id(SCSBusComponent),
        cv.Optional(CONF_TELEGRAM): cv.templatable(cv.hex_uint32_t),
        cv.Optional(CONF_TYPE): cv.templatable(cv.enum(TELEGRAM_TYPES, upper=False)),
        cv.Optional(CONF_ADDRESS): cv.templatable(cv.hex_uint16_t),
        cv.Optional(CONF_PAYLOAD): cv.templatable(cv.hex_uint8_t),
        cv.Optional(CONF_REPEAT): cv.templatable(cv.int_range(min=1, max=10)),
    }),
    validate
)

@automation.register_action(
    "scs_bus.send",
    SCSBusSendAction,
    SCS_BUS_SEND_SCHEMA,
    synchronous=True
)
async def scs_bus_send_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])

    if CONF_TELEGRAM in config:
        telegram_template_ = await cg.templatable(config[CONF_TELEGRAM], args, cg.uint32)
        cg.add(var.set_telegram(telegram_template_))

    if CONF_TYPE in config:
        type_template_ = await cg.templatable(config[CONF_TYPE], args, TELEGRAM_TYPE)
        cg.add(var.set_type(type_template_))

    if CONF_ADDRESS in config:
        address_template_ = await cg.templatable(config[CONF_ADDRESS], args, cg.uint16)
        cg.add(var.set_address(address_template_))

    if CONF_PAYLOAD in config:
        payload_template_ = await cg.templatable(config[CONF_PAYLOAD], args, cg.uint8)
        cg.add(var.set_payload(payload_template_))

    if CONF_REPEAT in config:
        repeat_template_ = await cg.templatable(config[CONF_REPEAT], args, cg.uint8)
        cg.add(var.set_repeat(repeat_template_))

    return var
