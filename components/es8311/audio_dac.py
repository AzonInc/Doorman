"""ES8311 audio codec.

Extended copy of the ESPHome es8311 component (@kroimon, @kahrendt). In addition to the
upstream options it exposes the analog PGA gain, the ADC digital volume, the ADC data
selection used for AEC reference loopback (register 0x44), ALC, ADC automute, DAC DRC,
the I2S format and the clock polarities. Gains and volumes can be changed at runtime.
"""

import esphome.codegen as cg
from esphome.components import i2c
from esphome.components.audio_dac import AudioDac
import esphome.config_validation as cv
from esphome.const import CONF_BITS_PER_SAMPLE, CONF_MIC_GAIN, CONF_SAMPLE_RATE
from esphome.types import ConfigType

CODEOWNERS = ["@kroimon", "@kahrendt", "@azoninc"]
DEPENDENCIES = ["i2c"]

es8311_ns = cg.esphome_ns.namespace("es8311")
ES8311 = es8311_ns.class_("ES8311", AudioDac, cg.Component, i2c.I2CDevice)

CONF_ES8311_ID = "es8311_id"
CONF_ENABLED = "enabled"
CONF_DAC_VOLUME = "dac_volume"
CONF_USE_MCLK = "use_mclk"
CONF_USE_MICROPHONE = "use_microphone"
CONF_MCLK_MULTIPLE = "mclk_multiple"
CONF_MCLK_INVERTED = "mclk_inverted"
CONF_SCLK_INVERTED = "sclk_inverted"
CONF_LRCLK_INVERTED = "lrclk_inverted"
CONF_I2S_FORMAT = "i2s_format"
CONF_PGA_GAIN = "pga_gain"
CONF_ADC_VOLUME = "adc_volume"
CONF_ADC_DATA_SELECT = "adc_data_select"
CONF_ADC_TO_DAC_LOOPBACK = "adc_to_dac_loopback"
CONF_ALC = "alc"
CONF_ADC_AUTOMUTE = "adc_automute"
CONF_DAC_DRC = "dac_drc"
CONF_DAC_RAMP_RATE = "dac_ramp_rate"
CONF_MAX_LEVEL = "max_level"
CONF_MIN_LEVEL = "min_level"
CONF_WINDOW_SIZE = "window_size"
CONF_NOISE_GATE = "noise_gate"
CONF_VOLUME = "volume"

es8311_resolution = es8311_ns.enum("ES8311Resolution")
ES8311_BITS_PER_SAMPLE_ENUM = {
    16: es8311_resolution.ES8311_RESOLUTION_16,
    24: es8311_resolution.ES8311_RESOLUTION_24,
    32: es8311_resolution.ES8311_RESOLUTION_32,
}

es8311_mic_gain = es8311_ns.enum("ES8311MicGain")
ES8311_MIC_GAIN_ENUM = es8311_mic_gain.options(
    "0DB",
    "6DB",
    "12DB",
    "18DB",
    "24DB",
    "30DB",
    "36DB",
    "42DB",
    prefix="ES8311_MIC_GAIN_",
)

es8311_pga_gain = es8311_ns.enum("ES8311PgaGain", is_class=False)
ES8311_PGA_GAIN_ENUM = es8311_pga_gain.options(
    "0DB",
    "3DB",
    "6DB",
    "9DB",
    "12DB",
    "15DB",
    "18DB",
    "21DB",
    "24DB",
    "27DB",
    "30DB",
    prefix="ES8311_PGA_GAIN_",
)

es8311_i2s_format = es8311_ns.enum("ES8311I2SFormat")
ES8311_I2S_FORMAT_ENUM = {
    "I2S": es8311_i2s_format.ES8311_I2S_FORMAT_I2S,
    "LEFT_JUSTIFIED": es8311_i2s_format.ES8311_I2S_FORMAT_LEFT_JUSTIFIED,
    "DSP": es8311_i2s_format.ES8311_I2S_FORMAT_DSP,
}

es8311_adc_data_select = es8311_ns.enum("ES8311AdcDataSelect")
ES8311_ADC_DATA_SELECT_ENUM = {
    # Both I2S channels carry the ADC (microphone) data
    "ADC": es8311_adc_data_select.ES8311_ADC_DATA_SELECT_ADC,
    # Left channel = DAC playback (AEC reference), right channel = ADC (microphone)
    "DAC_LEFT_ADC": es8311_adc_data_select.ES8311_ADC_DATA_SELECT_DAC_LEFT_ADC,
}


_validate_bits = cv.float_with_unit("bits", "bit")

_LEVEL_SCHEMA = cv.Schema(
    {
        cv.Optional(CONF_ENABLED, default=True): cv.boolean,
        cv.Optional(CONF_MAX_LEVEL, default=8): cv.int_range(min=0, max=15),
        cv.Optional(CONF_MIN_LEVEL, default=4): cv.int_range(min=0, max=15),
        cv.Optional(CONF_WINDOW_SIZE, default=6): cv.int_range(min=0, max=15),
    }
)

_AUTOMUTE_SCHEMA = cv.Schema(
    {
        cv.Optional(CONF_ENABLED, default=True): cv.boolean,
        cv.Optional(CONF_NOISE_GATE, default=8): cv.int_range(min=0, max=15),
        cv.Optional(CONF_WINDOW_SIZE, default=6): cv.int_range(min=0, max=15),
        cv.Optional(CONF_VOLUME, default=0): cv.int_range(min=0, max=7),
    }
)

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(ES8311),
            cv.Optional(CONF_BITS_PER_SAMPLE, default="16bit"): cv.All(
                _validate_bits, cv.enum(ES8311_BITS_PER_SAMPLE_ENUM)
            ),
            cv.Optional(CONF_SAMPLE_RATE, default=16000): cv.int_range(min=1),
            cv.Optional(CONF_USE_MCLK, default=True): cv.boolean,
            cv.Optional(CONF_MCLK_MULTIPLE, default=256): cv.int_range(min=1),
            cv.Optional(CONF_MCLK_INVERTED, default=False): cv.boolean,
            cv.Optional(CONF_SCLK_INVERTED, default=False): cv.boolean,
            cv.Optional(CONF_LRCLK_INVERTED, default=False): cv.boolean,
            cv.Optional(CONF_I2S_FORMAT, default="I2S"): cv.enum(
                ES8311_I2S_FORMAT_ENUM, upper=True
            ),
            # Microphone path
            cv.Optional(CONF_USE_MICROPHONE, default=False): cv.boolean,
            cv.Optional(CONF_PGA_GAIN, default="30DB"): cv.enum(
                ES8311_PGA_GAIN_ENUM, upper=True
            ),
            cv.Optional(CONF_MIC_GAIN, default="42DB"): cv.enum(
                ES8311_MIC_GAIN_ENUM, upper=True
            ),
            cv.Optional(CONF_ADC_VOLUME, default="4.5dB"): cv.All(
                cv.decibel, cv.float_range(min=-95.5, max=32.0)
            ),
            cv.Optional(CONF_ALC): _LEVEL_SCHEMA,
            cv.Optional(CONF_ADC_AUTOMUTE): _AUTOMUTE_SCHEMA,
            # ADC data output (register 0x44)
            cv.Optional(CONF_ADC_DATA_SELECT, default="ADC"): cv.Any(
                cv.enum(ES8311_ADC_DATA_SELECT_ENUM, upper=True),
                cv.int_range(min=0, max=7),
            ),
            cv.Optional(CONF_ADC_TO_DAC_LOOPBACK, default=False): cv.boolean,
            # DAC path
            cv.Optional(CONF_DAC_VOLUME, default="0dB"): cv.All(
                cv.decibel, cv.float_range(min=-95.5, max=32.0)
            ),
            cv.Optional(CONF_DAC_DRC): _LEVEL_SCHEMA,
            cv.Optional(CONF_DAC_RAMP_RATE, default=0): cv.int_range(min=0, max=15),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(i2c.i2c_device_schema(0x18))
)


async def to_code(config: ConfigType) -> None:
    var = await i2c.new_i2c_component(config)

    cg.add(var.set_bits_per_sample(config[CONF_BITS_PER_SAMPLE]))
    cg.add(var.set_sample_frequency(config[CONF_SAMPLE_RATE]))
    cg.add(var.set_use_mclk(config[CONF_USE_MCLK]))
    cg.add(var.set_mclk_multiple(config[CONF_MCLK_MULTIPLE]))
    cg.add(var.set_mclk_inverted(config[CONF_MCLK_INVERTED]))
    cg.add(var.set_sclk_inverted(config[CONF_SCLK_INVERTED]))
    cg.add(var.set_lrclk_inverted(config[CONF_LRCLK_INVERTED]))
    cg.add(var.set_i2s_format(config[CONF_I2S_FORMAT]))

    cg.add(var.set_use_mic(config[CONF_USE_MICROPHONE]))
    cg.add(var.set_pga_gain(config[CONF_PGA_GAIN]))
    cg.add(var.set_mic_gain(config[CONF_MIC_GAIN]))
    cg.add(var.set_adc_volume_db(config[CONF_ADC_VOLUME]))

    if alc := config.get(CONF_ALC):
        cg.add(
            var.set_alc(
                alc[CONF_ENABLED],
                alc[CONF_MAX_LEVEL],
                alc[CONF_MIN_LEVEL],
                alc[CONF_WINDOW_SIZE],
            )
        )

    if automute := config.get(CONF_ADC_AUTOMUTE):
        cg.add(
            var.set_adc_automute(
                automute[CONF_ENABLED],
                automute[CONF_NOISE_GATE],
                automute[CONF_WINDOW_SIZE],
                automute[CONF_VOLUME],
            )
        )

    cg.add(var.set_adc_data_select(config[CONF_ADC_DATA_SELECT]))
    cg.add(var.set_adc_to_dac_loopback(config[CONF_ADC_TO_DAC_LOOPBACK]))

    if drc := config.get(CONF_DAC_DRC):
        cg.add(
            var.set_dac_drc(
                drc[CONF_ENABLED],
                drc[CONF_MAX_LEVEL],
                drc[CONF_MIN_LEVEL],
                drc[CONF_WINDOW_SIZE],
            )
        )
    cg.add(var.set_volume_db(config[CONF_DAC_VOLUME]))
    cg.add(var.set_dac_ramp_rate(config[CONF_DAC_RAMP_RATE]))
