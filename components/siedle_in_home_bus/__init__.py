from esphome import automation, pins
from esphome.components.esp32 import add_idf_sdkconfig_option
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_RX_PIN, CONF_TX_PIN, CONF_DUMP, CONF_COMMAND, CONF_SOURCE, CONF_TYPE

CODEOWNERS = []
MULTI_CONF = True
CONF_SIEDLE_IN_HOME_BUS_ID = "siedle_in_home_bus_id"

siedle_in_home_bus_ns = cg.esphome_ns.namespace("siedle_in_home_bus")
SiedleInHomeBusComponent = siedle_in_home_bus_ns.class_("SiedleInHomeBusComponent", cg.Component)
SiedleInHomeBusTelegram = siedle_in_home_bus_ns.class_("SiedleInHomeBusTelegram")
SiedleInHomeBusSendAction = siedle_in_home_bus_ns.class_(
    "SiedleInHomeBusSendAction", automation.Action
)

TELEGRAM_TYPE = siedle_in_home_bus_ns.enum("TelegramType")
TELEGRAM_TYPES = {
    "unknown": TELEGRAM_TYPE.TELEGRAM_TYPE_UNKNOWN,
    "door_call": TELEGRAM_TYPE.TELEGRAM_TYPE_DOOR_CALL,
    "open_door": TELEGRAM_TYPE.TELEGRAM_TYPE_OPEN_DOOR,
    "light": TELEGRAM_TYPE.TELEGRAM_TYPE_LIGHT,
    "start_talking": TELEGRAM_TYPE.TELEGRAM_TYPE_START_TALKING,
    "stop_talking": TELEGRAM_TYPE.TELEGRAM_TYPE_STOP_TALKING,
    "callback": TELEGRAM_TYPE.TELEGRAM_TYPE_CALLBACK,
    "on_bus": TELEGRAM_TYPE.TELEGRAM_TYPE_ON_BUS,
    "online": TELEGRAM_TYPE.TELEGRAM_TYPE_ONLINE,
    "segment": TELEGRAM_TYPE.TELEGRAM_TYPE_SEGMENT,
    "address_request": TELEGRAM_TYPE.TELEGRAM_TYPE_ADDRESS_REQUEST,
    "address_confirm": TELEGRAM_TYPE.TELEGRAM_TYPE_ADDRESS_CONFIRM,
    "delete_addresses": TELEGRAM_TYPE.TELEGRAM_TYPE_DELETE_ADDRESSES,
    "programming_mode_start": TELEGRAM_TYPE.TELEGRAM_TYPE_PROGRAMMING_MODE_START,
    "programming_mode_stop": TELEGRAM_TYPE.TELEGRAM_TYPE_PROGRAMMING_MODE_STOP,
    "programming_mode_device": TELEGRAM_TYPE.TELEGRAM_TYPE_PROGRAMMING_MODE_DEVICE,
}

# C++ helper that turns a TelegramType into its command code
telegram_type_to_command = siedle_in_home_bus_ns.telegram_type_to_command

CONF_CARRIER_PIN = "carrier_pin"
CONF_LOAD_PIN = "load_pin"
CONF_DESTINATION = "destination"
CONF_DESTINATION_BUS = "destination_bus"
CONF_SOURCE_BUS = "source_bus"
CONF_ON_TELEGRAM = "on_telegram"
CONF_TELEGRAM = "telegram"

CONFIG_TELEGRAM_SCHEMA = cv.Schema(
    {
        cv.Required(CONF_COMMAND): cv.All(cv.hex_int_range(max=63), cv.uint32_t),
        cv.Required(CONF_DESTINATION): cv.All(cv.hex_int_range(max=31), cv.uint8_t),
        cv.Optional(CONF_DESTINATION_BUS, default=0x08): cv.All(cv.hex_int_range(max=15), cv.uint8_t),
        cv.Required(CONF_SOURCE): cv.All(cv.hex_int_range(max=31), cv.uint8_t),
        cv.Optional(CONF_SOURCE_BUS, default=0x08): cv.All(cv.hex_int_range(max=15), cv.uint8_t),
    }
)


CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(SiedleInHomeBusComponent),
        cv.Required(CONF_CARRIER_PIN): pins.internal_gpio_input_pin_schema,
        cv.Required(CONF_RX_PIN): pins.internal_gpio_input_pin_schema,
        cv.Required(CONF_LOAD_PIN): pins.internal_gpio_output_pin_schema,
        cv.Required(CONF_TX_PIN): pins.internal_gpio_output_pin_schema,
        cv.Optional(CONF_DUMP, default=True): cv.boolean,
        cv.Optional(CONF_ON_TELEGRAM): automation.validate_automation({}),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    # Required for ESP_TIMER_ISR dispatch mode: must be set in the IDF sdkconfig
    # (a cg.add_define() only injects a C #define and does not enable the Kconfig option)
    add_idf_sdkconfig_option("CONFIG_ESP_TIMER_SUPPORTS_ISR_DISPATCH_METHOD", True)
    add_idf_sdkconfig_option("CONFIG_ESP_TIMER_IN_IRAM", True)

    cg.add_global(siedle_in_home_bus_ns.using)
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    pin = await cg.gpio_pin_expression(config[CONF_CARRIER_PIN])
    cg.add(var.set_carrier_pin(pin))
    pin = await cg.gpio_pin_expression(config[CONF_RX_PIN])
    cg.add(var.set_rx_pin(pin))
    pin = await cg.gpio_pin_expression(config[CONF_LOAD_PIN])
    cg.add(var.set_load_pin(pin))
    pin = await cg.gpio_pin_expression(config[CONF_TX_PIN])
    cg.add(var.set_tx_pin(pin))
    cg.add(var.set_dump(config[CONF_DUMP]))

    for conf in config.get(CONF_ON_TELEGRAM, []):
        await automation.build_callback_automation(
            var, "add_on_telegram_callback", [(SiedleInHomeBusTelegram, "x")], conf
        )


def _validate_send(config):
    has_telegram = CONF_TELEGRAM in config
    has_command = CONF_COMMAND in config or CONF_TYPE in config
    if CONF_COMMAND in config and CONF_TYPE in config:
        raise cv.Invalid("'type' cannot be combined with 'command'.")
    if not has_telegram and not has_command:
        raise cv.Invalid("Either 'telegram' or 'type' / 'command' (with 'destination' and 'source') must be set.")
    if has_telegram and has_command:
        raise cv.Invalid("'telegram' cannot be combined with 'type' or 'command'.")
    if has_command and CONF_DESTINATION not in config:
        raise cv.Invalid("'destination' is required when 'type' or 'command' is set.")
    if has_command and CONF_SOURCE not in config:
        raise cv.Invalid("'source' is required when 'type' or 'command' is set.")
    return config


SIEDLE_SEND_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.use_id(SiedleInHomeBusComponent),
            cv.Optional(CONF_TELEGRAM): cv.templatable(cv.hex_uint32_t),
            cv.Optional(CONF_TYPE): cv.templatable(cv.enum(TELEGRAM_TYPES, upper=False)),
            cv.Optional(CONF_COMMAND): cv.templatable(cv.hex_uint8_t),
            cv.Optional(CONF_DESTINATION): cv.templatable(cv.hex_uint8_t),
            cv.Optional(CONF_DESTINATION_BUS, default=0x08): cv.templatable(cv.hex_uint8_t),
            cv.Optional(CONF_SOURCE): cv.templatable(cv.hex_uint8_t),
            cv.Optional(CONF_SOURCE_BUS, default=0x08): cv.templatable(cv.hex_uint8_t),
        }
    ),
    _validate_send,
)


@automation.register_action(
    "siedle_in_home_bus.send",
    SiedleInHomeBusSendAction,
    SIEDLE_SEND_SCHEMA,
    synchronous=True,
)
async def siedle_in_home_bus_send_to_code(config, action_id, template_args, args):
    var = cg.new_Pvariable(action_id, template_args)
    await cg.register_parented(var, config[CONF_ID])

    if (raw := config.get(CONF_TELEGRAM)) is not None:
        cg.add(var.set_raw(await cg.templatable(raw, args, cg.uint32)))
    else:
        if CONF_TYPE in config:
            cg.add(var.set_type(await cg.templatable(config[CONF_TYPE], args, TELEGRAM_TYPE)))
        else:
            cg.add(var.set_command(await cg.templatable(config[CONF_COMMAND], args, cg.uint8)))
        cg.add(var.set_destination(await cg.templatable(config[CONF_DESTINATION], args, cg.uint8)))
        cg.add(var.set_destination_bus(await cg.templatable(config[CONF_DESTINATION_BUS], args, cg.uint8)))
        cg.add(var.set_source(await cg.templatable(config[CONF_SOURCE], args, cg.uint8)))
        cg.add(var.set_source_bus(await cg.templatable(config[CONF_SOURCE_BUS], args, cg.uint8)))

    return var
