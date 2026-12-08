"""Number entities for the ES8311 codec: DAC volume, ADC volume, analog PGA gain and ADC gain scale, all in dB.

Values are stored in flash and restored on boot."""

import esphome.codegen as cg
from esphome.components import number
import esphome.config_validation as cv
from esphome.const import (
    CONF_MAX_VALUE,
    CONF_MIN_VALUE,
    CONF_MIC_GAIN,
    CONF_STEP,
    ENTITY_CATEGORY_CONFIG,
)
from esphome.types import ConfigType

from .audio_dac import (
    CONF_ADC_VOLUME,
    CONF_DAC_VOLUME,
    CONF_ES8311_ID,
    CONF_PGA_GAIN,
    ES8311,
)

UNIT_DECIBEL = "dB"


def _db_number_schema(icon: str, min_value: float, max_value: float, step: float):
    return number.number_schema(
        number.ApplyNumber,
        entity_category=ENTITY_CATEGORY_CONFIG,
        icon=icon,
        unit_of_measurement=UNIT_DECIBEL,
    ).extend(
        {
            cv.Optional(CONF_MIN_VALUE, default=min_value): cv.float_,
            cv.Optional(CONF_MAX_VALUE, default=max_value): cv.float_,
            cv.Optional(CONF_STEP, default=step): cv.positive_float,
        }
    )


# key: (setter name on the hub, apply call)
_NUMBERS = {
    CONF_DAC_VOLUME: ("set_dac_volume_number", "apply_dac_volume(value)"),
    CONF_ADC_VOLUME: ("set_adc_volume_number", "apply_adc_volume(value)"),
    CONF_PGA_GAIN: ("set_pga_gain_number", "apply_pga_gain(value)"),
    CONF_MIC_GAIN: ("set_mic_gain_number", "apply_mic_gain(value)"),
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ES8311_ID): cv.use_id(ES8311),
        cv.Optional(CONF_DAC_VOLUME): _db_number_schema("mdi:volume-high", -95.5, 32.0, 0.5),
        cv.Optional(CONF_ADC_VOLUME): _db_number_schema("mdi:microphone", -95.5, 32.0, 0.5),
        cv.Optional(CONF_PGA_GAIN): _db_number_schema("mdi:microphone-plus", 0, 30, 3),
        cv.Optional(CONF_MIC_GAIN): _db_number_schema("mdi:microphone-plus", 0, 42, 6),
    }
)


async def to_code(config: ConfigType) -> None:
    cg.add_define("USE_ES8311_NUMBER")
    hub = await cg.get_variable(config[CONF_ES8311_ID])
    numbers = number.sub_numbers(config, parent=hub)
    for key, (setter, apply) in _NUMBERS.items():
        if (conf := config.get(key)) is None:
            continue
        await numbers(
            key,
            getattr(hub, setter),
            min_value=conf[CONF_MIN_VALUE],
            max_value=conf[CONF_MAX_VALUE],
            step=conf[CONF_STEP],
            apply=apply,
            publish="before",
        )
