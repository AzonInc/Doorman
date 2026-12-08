"""Switch entities for the ES8311 codec: ALC, ADC automute and DAC DRC."""

import esphome.codegen as cg
from esphome.components import switch
import esphome.config_validation as cv
from esphome.const import ENTITY_CATEGORY_CONFIG
from esphome.types import ConfigType

from .audio_dac import CONF_ADC_AUTOMUTE, CONF_ALC, CONF_DAC_DRC, CONF_ES8311_ID, ES8311


def _switch_schema(icon: str):
    # "DISABLED" keeps the state configured under audio_dac unless the user sets a restore_mode
    return switch.switch_schema(
        switch.ApplySwitch,
        entity_category=ENTITY_CATEGORY_CONFIG,
        icon=icon,
        default_restore_mode="DISABLED",
    )


# key: (setter name on the hub, apply call)
_SWITCHES = {
    CONF_ALC: ("set_alc_switch", "apply_alc(state)"),
    CONF_ADC_AUTOMUTE: ("set_adc_automute_switch", "apply_adc_automute(state)"),
    CONF_DAC_DRC: ("set_dac_drc_switch", "apply_dac_drc(state)"),
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_ES8311_ID): cv.use_id(ES8311),
        cv.Optional(CONF_ALC): _switch_schema("mdi:auto-fix"),
        cv.Optional(CONF_ADC_AUTOMUTE): _switch_schema("mdi:microphone-off"),
        cv.Optional(CONF_DAC_DRC): _switch_schema("mdi:waveform"),
    }
)


async def to_code(config: ConfigType) -> None:
    cg.add_define("USE_ES8311_SWITCH")
    hub = await cg.get_variable(config[CONF_ES8311_ID])

    switches = switch.sub_switches(config, parent=hub)
    for key, (setter, apply) in _SWITCHES.items():
        await switches(key, getattr(hub, setter), apply=apply, publish="before")
