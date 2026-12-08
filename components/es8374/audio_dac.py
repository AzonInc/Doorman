import esphome.codegen as cg
from esphome.components import i2c
from esphome.components.audio_dac import AudioDac
import esphome.config_validation as cv
from esphome.const import CONF_BITS_PER_SAMPLE, CONF_ID, CONF_MIC_GAIN, CONF_SAMPLE_RATE

CODEOWNERS = ["@azoninc"]
DEPENDENCIES = ["i2c"]

es8374_ns = cg.esphome_ns.namespace("es8374")
ES8374 = es8374_ns.class_("ES8374", AudioDac, cg.Component, i2c.I2CDevice)

CONF_ADC_INPUT = "adc_input"
CONF_DIFFERENTIAL_INPUT = "differential_input"
CONF_SPEAKER_OUTPUT = "speaker_output"
CONF_MONO_OUTPUT = "mono_output"

es8374_resolution = es8374_ns.enum("ES8374Resolution")
ES8374_BITS_PER_SAMPLE_ENUM = {
    16: es8374_resolution.ES8374_RESOLUTION_16,
    24: es8374_resolution.ES8374_RESOLUTION_24,
    32: es8374_resolution.ES8374_RESOLUTION_32,
}

es8374_mic_gain = es8374_ns.enum("ES8374MicGain")
ES8374_MIC_GAIN_ENUM = {
    "0DB": es8374_mic_gain.ES8374_MIC_GAIN_0DB,
    "3DB": es8374_mic_gain.ES8374_MIC_GAIN_3DB,
    "6DB": es8374_mic_gain.ES8374_MIC_GAIN_6DB,
    "9DB": es8374_mic_gain.ES8374_MIC_GAIN_9DB,
    "12DB": es8374_mic_gain.ES8374_MIC_GAIN_12DB,
    "15DB": es8374_mic_gain.ES8374_MIC_GAIN_15DB,
    "18DB": es8374_mic_gain.ES8374_MIC_GAIN_18DB,
    "21DB": es8374_mic_gain.ES8374_MIC_GAIN_21DB,
    "24DB": es8374_mic_gain.ES8374_MIC_GAIN_24DB,
}

es8374_adc_input = es8374_ns.enum("ES8374AdcInput")
ES8374_ADC_INPUT_ENUM = {
    "INPUT1": es8374_adc_input.ES8374_ADC_INPUT_1,
    "INPUT2": es8374_adc_input.ES8374_ADC_INPUT_2,
}

_validate_bits = cv.float_with_unit("bits", "bit")

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(ES8374),
            cv.Optional(CONF_BITS_PER_SAMPLE, default="16bit"): cv.All(
                _validate_bits, cv.enum(ES8374_BITS_PER_SAMPLE_ENUM)
            ),
            cv.Optional(CONF_SAMPLE_RATE, default=16000): cv.int_range(min=1),
            cv.Optional(CONF_MIC_GAIN, default="15DB"): cv.enum(
                ES8374_MIC_GAIN_ENUM, upper=True
            ),
            cv.Optional(CONF_ADC_INPUT, default="INPUT1"): cv.enum(
                ES8374_ADC_INPUT_ENUM, upper=True
            ),
            cv.Optional(CONF_DIFFERENTIAL_INPUT, default=True): cv.boolean,
            cv.Optional(CONF_SPEAKER_OUTPUT, default=True): cv.boolean,
            cv.Optional(CONF_MONO_OUTPUT, default=True): cv.boolean,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(i2c.i2c_device_schema(0x10))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    cg.add(var.set_bits_per_sample(config[CONF_BITS_PER_SAMPLE]))
    cg.add(var.set_sample_frequency(config[CONF_SAMPLE_RATE]))
    cg.add(var.set_mic_gain(config[CONF_MIC_GAIN]))
    cg.add(var.set_adc_input(config[CONF_ADC_INPUT]))
    cg.add(var.set_differential_input(config[CONF_DIFFERENTIAL_INPUT]))
    cg.add(var.set_speaker_output(config[CONF_SPEAKER_OUTPUT]))
    cg.add(var.set_mono_output(config[CONF_MONO_OUTPUT]))
