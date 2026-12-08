#include "es8374.h"
#include "es8374_const.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include <cinttypes>

namespace esphome {
namespace es8374 {

static const char *const TAG = "es8374";

// Mark the component as failed; use only in setup
#define ES8374_ERROR_FAILED(func) \
  if (!(func)) { \
    this->mark_failed(); \
    return; \
  }
// Return false; use outside of setup
#define ES8374_ERROR_CHECK(func) \
  if (!(func)) { \
    return false; \
  }

void ES8374::setup() {
  // Reset the whole chip, then release the reset
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG00_RESET, 0x3F));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG00_RESET, 0x03));
  // Enable all clocks
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG01_CLOCK_MANAGER, 0x7F));

  ES8374_ERROR_FAILED(this->configure_clock_());

  // ADC / DAC digital defaults and timing
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG24_ADC_CTRL, 0x08));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG36_DAC_CTRL, 0x00));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG12_TIMING1, 0x30));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG13_TIMING2, 0x20));

  ES8374_ERROR_FAILED(this->configure_format_());

  // Class-D clock divider = 33 to avoid a high frequency tone on the loudspeaker
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG08_CLASSD_DIV, 0x21));

  // Start the chip state machine
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG00_RESET, 0x80));

  // Analog reference and power
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG14_ANALOG_SYSTEM, 0x8A));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG15_ANALOG_POWER, 0x40));

  // Digital volumes: ADC 0 dB, DAC muted until set_volume() below
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG25_ADC_VOLUME, 0x00));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG38_DAC_VOLUME, ES8374_VOLUME_MIN));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG28_ALC, 0x00));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG37_DAC_CTRL2, 0x30));

  // GPIO1 = DMIC clock out, GPIO2 = PLL clock out; automute settings
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG6D_GPIO, 0x60));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG71_AUTOMUTE, 0x05));
  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG73_MISC, 0x70));

  ES8374_ERROR_FAILED(this->configure_output_());
  ES8374_ERROR_FAILED(this->configure_mic_());

  ES8374_ERROR_FAILED(this->write_byte(ES8374_REG37_DAC_CTRL2, 0x00));

  ES8374_ERROR_FAILED(this->start_());

  this->setup_done_ = true;

  // 0 dB
  this->set_volume(1.0f);
}

void ES8374::dump_config() {
  ESP_LOGCONFIG(TAG,
                "ES8374 Audio Codec:\n"
                "  Bits per Sample: %" PRIu8 "\n"
                "  Sample Rate: %" PRIu32 "\n"
                "  MCLK: %" PRIu32 " x Sample Rate\n"
                "  Mic Gain: %u dB\n"
                "  ADC Input: %u\n"
                "  Differential Input: %s\n"
                "  Speaker Output: %s\n"
                "  Mono Output: %s",
                this->resolution_out_, this->sample_frequency_, this->mclk_multiple_, this->mic_gain_ * 3,
                this->adc_input_, YESNO(this->differential_input_), YESNO(this->speaker_output_),
                YESNO(this->mono_output_));
  LOG_I2C_DEVICE(this);

  if (this->is_failed()) {
    ESP_LOGCONFIG(TAG, "  Failed to initialize!");
  }
}

bool ES8374::set_volume(float volume) {
  volume = clamp(volume, 0.0f, 1.0f);
  // 0.0 -> 192 (-96 dB), 1.0 -> 0 (0 dB), 0.5 dB per step
  uint8_t reg38 = remap<uint8_t, float>(volume, 0.0f, 1.0f, ES8374_VOLUME_MIN, 0);
  return this->write_byte(ES8374_REG38_DAC_VOLUME, reg38);
}

float ES8374::volume() {
  uint8_t reg38 = ES8374_VOLUME_MIN;
  this->read_byte(ES8374_REG38_DAC_VOLUME, &reg38);
  if (reg38 > ES8374_VOLUME_MIN)
    reg38 = ES8374_VOLUME_MIN;
  return remap<float, uint8_t>(reg38, ES8374_VOLUME_MIN, 0, 0.0f, 1.0f);
}

bool ES8374::set_adc_volume(float volume) {
  volume = clamp(volume, 0.0f, 1.0f);
  uint8_t reg25 = remap<uint8_t, float>(volume, 0.0f, 1.0f, ES8374_VOLUME_MIN, 0);
  return this->write_byte(ES8374_REG25_ADC_VOLUME, reg25);
}

void ES8374::set_mic_gain(ES8374MicGain mic_gain) {
  this->mic_gain_ = mic_gain;
  if (this->setup_done_) {
    uint8_t gain = static_cast<uint8_t>(mic_gain) & 0x0F;
    this->write_byte(ES8374_REG22_ADC_PGA_GAIN, gain | (gain << 4));
  }
}

uint8_t ES8374::calculate_resolution_value(ES8374Resolution resolution) {
  switch (resolution) {
    case ES8374_RESOLUTION_16:
      return (3 << 2);
    case ES8374_RESOLUTION_18:
      return (2 << 2);
    case ES8374_RESOLUTION_20:
      return (1 << 2);
    case ES8374_RESOLUTION_24:
      return (0 << 2);
    case ES8374_RESOLUTION_32:
      return (4 << 2);
    default:
      return 0;
  }
}

bool ES8374::configure_clock_() {
  // Slave mode: BCLK and LRCK are provided by the ESP32; keep bit 7 of register 0x0F cleared
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG0F_MASTER_MODE, 0x80, 0x00));

  // PLL setup as used by the Espressif reference driver with MCLK = 256 x sample rate
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG6F_PLL_MODE, 0xA0));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG72_PLL_MODE2, 0x41));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG09_PLL_CTRL, 0x01));  // PLL reset on
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG0C_PLL_K_H, 0x22));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG0D_PLL_K_M, 0x2E));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG0E_PLL_K_L, 0xC6));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG0A_PLL_N_H, 0x3A));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG0B_PLL_N, 0x07));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG09_PLL_CTRL, 0x41));  // PLL reset off

  // BCLK divider (only used in master mode, but keep it consistent with the frame size):
  // MCLK / BCLK = mclk_multiple / (2 channels * bits per sample)
  uint32_t bclk_ratio = this->mclk_multiple_ / (2 * static_cast<uint32_t>(this->resolution_out_));
  uint8_t bclk_div = 4;  // reference driver default (BCLK = 64 x sample rate)
  for (uint8_t i = 1; i < sizeof(ES8374_BCLK_DIV_TABLE); i++) {
    if (ES8374_BCLK_DIV_TABLE[i] == bclk_ratio) {
      bclk_div = i;
      break;
    }
  }
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG0F_MASTER_MODE, 0x1F, bclk_div));

  // LRCK divider: MCLK / LRCK
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG06_LRCK_DIV_H, (this->mclk_multiple_ >> 8) & 0xFF));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG07_LRCK_DIV_L, this->mclk_multiple_ & 0xFF));

  return true;
}

bool ES8374::configure_format_() {
  // Bits [4:2]: word length, bits [1:0]: 00 = I2S (Philips) format
  uint8_t adc_sdp = calculate_resolution_value(this->resolution_in_);
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG10_ADC_SDP, 0x1F, adc_sdp));

  uint8_t dac_sdp = calculate_resolution_value(this->resolution_out_);
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG11_DAC_SDP, 0x1F, dac_sdp));

  return true;
}

bool ES8374::configure_mic_() {
  // Input select (bits [5:4]) and differential to single ended PGA (bit 2)
  uint8_t reg21 = (static_cast<uint8_t>(this->adc_input_) & 0x03) << 4;
  if (this->differential_input_) {
    reg21 |= BIT(2);
  }
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG21_ADC_INPUT, 0x34, reg21));

  // PGA gain, the same value in both nibbles
  uint8_t gain = static_cast<uint8_t>(this->mic_gain_) & 0x0F;
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG22_ADC_PGA_GAIN, gain | (gain << 4)));

  return true;
}

bool ES8374::configure_output_() {
  // MONOOUT: enabled but muted until start_()
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1A_MONOOUT, 0xA0));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1B_MONOOUT_GAIN, 0x19));

  // Speaker mixer: route the DAC into the speaker mixer
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1C_SPK_MIXER, 0x90));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1D_SPK_CTRL, 0x01));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1F_SPK_GAIN, 0x00));
  // Class-D off until start_()
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1E_SPK_CLASSD, 0x20));

  return true;
}

bool ES8374::start_() {
  // Power up ADC, PGA and the ADC serial port
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG21_ADC_INPUT, 0xC0, 0x00));
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG10_ADC_SDP, 0xC0, 0x00));

  // Mute MONOOUT and speaker while powering up the DAC
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG1A_MONOOUT, 0x28, 0x08));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1D_SPK_CTRL, 0x12));
  ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1E_SPK_CLASSD, 0x20));

  // Power up the DAC
  ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG15_ANALOG_POWER, 0x20, 0x00));

  // MONOOUT: enable and unmute
  if (this->mono_output_) {
    ES8374_ERROR_CHECK(this->update_bits_(ES8374_REG1A_MONOOUT, 0x28, 0x20));
  }

  // Speaker: unmute and enable the class-D amplifier
  if (this->speaker_output_) {
    ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1D_SPK_CTRL, 0x02));
    ES8374_ERROR_CHECK(this->write_byte(ES8374_REG1E_SPK_CLASSD, 0xA0));
  }

  return this->set_mute_state_(false);
}

bool ES8374::set_mute_state_(bool mute_state) {
  this->is_muted_ = mute_state;
  return this->update_bits_(ES8374_REG36_DAC_CTRL, BIT(5), mute_state ? BIT(5) : 0);
}

bool ES8374::update_bits_(uint8_t reg, uint8_t mask, uint8_t value) {
  uint8_t current;
  ES8374_ERROR_CHECK(this->read_byte(reg, &current));
  uint8_t updated = (current & ~mask) | (value & mask);
  if (updated == current)
    return true;
  return this->write_byte(reg, updated);
}

}  // namespace es8374
}  // namespace esphome
