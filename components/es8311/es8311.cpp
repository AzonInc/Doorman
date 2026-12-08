#include "es8311.h"
#include "es8311_const.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include <cinttypes>
#include <cmath>

namespace esphome::es8311 {

ESPHOME_LOG_TAG(TAG, "es8311");

// Mark the component as failed; use only in setup
#define ES8311_ERROR_FAILED(func) \
  if (!(func)) { \
    this->mark_failed(LOG_STR("Failed to initialize")); \
    return; \
  }
// Return false; use outside of setup
#define ES8311_ERROR_CHECK(func) \
  if (!(func)) { \
    return false; \
  }

// Register 0x17 / 0x32 value for 0 dB digital volume
static const uint8_t ES8311_VOLUME_0DB = 0xBF;

static constexpr i2c::I2CRegValue ES8311_POWER_UP[] PROGMEM = {
    // Power up analog circuitry
    {ES8311_REG0D_SYSTEM, 0x01},
    // Enable analog PGA, enable ADC modulator
    {ES8311_REG0E_SYSTEM, 0x02},
    // Power up DAC
    {ES8311_REG12_SYSTEM, 0x00},
    // Enable output to HP drive
    {ES8311_REG13_SYSTEM, 0x10},
    // ADC Equalizer bypass, cancel DC offset in digital domain
    {ES8311_REG1C_ADC, 0x6A},
    // Power On
    {ES8311_REG00_RESET, 0x80},
};

void ES8311::setup() {
  // Restored entity values override the YAML defaults
  this->load_entity_states_();

  // Reset
  ES8311_ERROR_FAILED(this->write_byte(ES8311_REG00_RESET, 0x1F));
  ES8311_ERROR_FAILED(this->write_byte(ES8311_REG00_RESET, 0x00));

  ES8311_ERROR_FAILED(this->configure_clock_());
  ES8311_ERROR_FAILED(this->configure_format_());
  ES8311_ERROR_FAILED(this->configure_mic_());
  ES8311_ERROR_FAILED(this->configure_alc_());
  ES8311_ERROR_FAILED(this->configure_adc_data_select_());
  ES8311_ERROR_FAILED(this->configure_dac_());

  // Set initial volume
  ES8311_ERROR_FAILED(this->write_byte(ES8311_REG32_DAC, this->dac_volume_reg_));

  ES8311_ERROR_FAILED(this->write_registers(ES8311_POWER_UP));

  this->setup_done_ = true;
  this->publish_entity_states_();
}

void ES8311::dump_config() {
  ESP_LOGCONFIG(TAG,
                "ES8311 Audio Codec:\n"
                "  Use MCLK: %s\n"
                "  MCLK Multiple: %" PRIu32 "\n"
                "  I2S Format: %u\n"
                "  Use Microphone: %s\n"
                "  PGA Gain: %u dB\n"
                "  Mic Gain: %u dB\n"
                "  ADC Volume: %.1f dB\n"
                "  DAC Volume: %.1f dB\n"
                "  ADC Data Select: %u\n"
                "  ALC: %s\n"
                "  ADC Automute: %s\n"
                "  DAC DRC: %s\n"
                "  DAC Bits per Sample: %" PRIu8 "\n"
                "  Sample Rate: %" PRIu32,
                YESNO(this->use_mclk_), this->mclk_multiple_, this->i2s_format_, YESNO(this->use_mic_),
                this->pga_gain_ * 3, this->mic_gain_ * 6, this->adc_volume_db(), this->volume_db(),
                this->adc_data_select_, YESNO(this->alc_.configured && this->alc_.enabled),
                YESNO(this->automute_.configured && this->automute_.enabled),
                YESNO(this->drc_.configured && this->drc_.enabled), this->resolution_out_, this->sample_frequency_);
  LOG_I2C_DEVICE(this);
#ifdef USE_ES8311_NUMBER
  LOG_NUMBER("  ", "DAC Volume", this->dac_volume_number_);
  LOG_NUMBER("  ", "ADC Volume", this->adc_volume_number_);
  LOG_NUMBER("  ", "PGA Gain", this->pga_gain_number_);
  LOG_NUMBER("  ", "Mic Gain", this->mic_gain_number_);
#endif
#ifdef USE_ES8311_SWITCH
  LOG_SWITCH("  ", "ALC", this->alc_switch_);
  LOG_SWITCH("  ", "ADC Automute", this->adc_automute_switch_);
  LOG_SWITCH("  ", "DAC DRC", this->dac_drc_switch_);
#endif
}

////////////////////
// Volume / gains //
////////////////////

uint8_t ES8311::volume_db_to_reg(float db) {
  db = clamp(db, -95.5f, 32.0f);
  int reg = (int) ES8311_VOLUME_0DB + (int) lroundf(db * 2.0f);
  return (uint8_t) clamp(reg, 0, 255);
}

bool ES8311::set_volume(float volume) {
  volume = clamp(volume, 0.0f, 1.0f);
  this->dac_volume_reg_ = remap<uint8_t, float>(volume, 0.0f, 1.0f, 0, 255);
  if (!this->setup_done_)
    return true;
  return this->write_byte(ES8311_REG32_DAC, this->dac_volume_reg_);
}

float ES8311::volume() {
  uint8_t reg32 = this->dac_volume_reg_;
  this->read_byte(ES8311_REG32_DAC, &reg32);
  return remap<float, uint8_t>(reg32, 0, 255, 0.0f, 1.0f);
}

void ES8311::set_volume_db(float db) {
  this->dac_volume_reg_ = volume_db_to_reg(db);
  if (this->setup_done_)
    this->write_byte(ES8311_REG32_DAC, this->dac_volume_reg_);
}

float ES8311::volume_db() {
  uint8_t reg32 = this->dac_volume_reg_;
  if (this->setup_done_)
    this->read_byte(ES8311_REG32_DAC, &reg32);
  return (reg32 - (int) ES8311_VOLUME_0DB) * 0.5f;
}

void ES8311::set_pga_gain(ES8311PgaGain pga_gain) {
  this->pga_gain_ = pga_gain;
  if (this->setup_done_)
    this->configure_mic_();
}

void ES8311::set_pga_gain_db(float db) {
  int idx = clamp((int) lroundf(db / 3.0f), 0, (int) ES8311_PGA_GAIN_30DB);
  this->set_pga_gain(static_cast<ES8311PgaGain>(idx));
}

void ES8311::set_mic_gain(ES8311MicGain mic_gain) {
  this->mic_gain_ = mic_gain;
  if (this->setup_done_)
    this->configure_mic_();
}

void ES8311::set_mic_gain_db(float db) {
  int idx = clamp((int) lroundf(db / 6.0f), 0, (int) ES8311_MIC_GAIN_42DB);
  this->set_mic_gain(static_cast<ES8311MicGain>(idx));
}

void ES8311::set_adc_volume_db(float db) {
  this->adc_volume_reg_ = volume_db_to_reg(db);
  if (this->setup_done_)
    this->write_byte(ES8311_REG17_ADC, this->adc_volume_reg_);
}

bool ES8311::set_adc_volume(float volume) {
  volume = clamp(volume, 0.0f, 1.0f);
  this->adc_volume_reg_ = remap<uint8_t, float>(volume, 0.0f, 1.0f, 0, 255);
  if (!this->setup_done_)
    return true;
  return this->write_byte(ES8311_REG17_ADC, this->adc_volume_reg_);
}

float ES8311::adc_volume() {
  uint8_t reg17 = this->adc_volume_reg_;
  this->read_byte(ES8311_REG17_ADC, &reg17);
  return remap<float, uint8_t>(reg17, 0, 255, 0.0f, 1.0f);
}

///////////////////////////////
// ADC data select / ALC / DRC //
///////////////////////////////

void ES8311::set_adc_data_select(uint8_t select) {
  this->adc_data_select_ = select & 0x07;
  if (this->setup_done_)
    this->configure_adc_data_select_();
}

void ES8311::set_adc_to_dac_loopback(bool enable) {
  this->adc_to_dac_loopback_ = enable;
  if (this->setup_done_)
    this->configure_adc_data_select_();
}

void ES8311::set_alc(bool enabled, uint8_t max_level, uint8_t min_level, uint8_t window_size) {
  this->alc_.configured = true;
  this->alc_.enabled = enabled;
  this->alc_.max_level = max_level & 0x0F;
  this->alc_.min_level = min_level & 0x0F;
  this->alc_.window_size = window_size & 0x0F;
  if (this->setup_done_)
    this->configure_alc_();
}

void ES8311::set_alc_enabled(bool enabled) {
  this->alc_.configured = true;
  this->alc_.enabled = enabled;
  if (this->setup_done_)
    this->configure_alc_();
}

void ES8311::set_adc_automute(bool enabled, uint8_t noise_gate, uint8_t window_size, uint8_t volume) {
  this->automute_.configured = true;
  this->automute_.enabled = enabled;
  this->automute_.noise_gate = noise_gate & 0x0F;
  this->automute_.window_size = window_size & 0x0F;
  this->automute_.volume = volume & 0x07;
  if (this->setup_done_)
    this->configure_alc_();
}

void ES8311::set_adc_automute_enabled(bool enabled) {
  this->automute_.configured = true;
  this->automute_.enabled = enabled;
  if (this->setup_done_)
    this->configure_alc_();
}

void ES8311::set_dac_drc(bool enabled, uint8_t max_level, uint8_t min_level, uint8_t window_size) {
  this->drc_.configured = true;
  this->drc_.enabled = enabled;
  this->drc_.max_level = max_level & 0x0F;
  this->drc_.min_level = min_level & 0x0F;
  this->drc_.window_size = window_size & 0x0F;
  if (this->setup_done_)
    this->configure_dac_();
}

void ES8311::set_dac_drc_enabled(bool enabled) {
  this->drc_.configured = true;
  this->drc_.enabled = enabled;
  if (this->setup_done_)
    this->configure_dac_();
}

void ES8311::set_dac_ramp_rate(uint8_t ramp_rate) {
  this->dac_ramp_rate_ = ramp_rate & 0x0F;
  if (this->setup_done_)
    this->configure_dac_();
}

//////////////////////
// Entity callbacks //
//////////////////////

void ES8311::apply_dac_volume(float db) {
  this->set_volume_db(db);
#ifdef USE_ES8311_NUMBER
  this->dac_volume_pref_.save(&db);
#endif
}

void ES8311::apply_adc_volume(float db) {
  this->set_adc_volume_db(db);
#ifdef USE_ES8311_NUMBER
  this->adc_volume_pref_.save(&db);
#endif
}

void ES8311::apply_pga_gain(float db) {
  this->set_pga_gain_db(db);
#ifdef USE_ES8311_NUMBER
  this->pga_gain_pref_.save(&db);
#endif
}

void ES8311::apply_mic_gain(float db) {
  this->set_mic_gain_db(db);
#ifdef USE_ES8311_NUMBER
  this->mic_gain_pref_.save(&db);
#endif
}

void ES8311::load_entity_states_() {
#ifdef USE_ES8311_NUMBER
  float value;
  if (this->dac_volume_number_ != nullptr) {
    this->dac_volume_pref_ = this->dac_volume_number_->make_entity_preference<float>();
    if (this->dac_volume_pref_.load(&value))
      this->dac_volume_reg_ = volume_db_to_reg(value);
  }
  if (this->adc_volume_number_ != nullptr) {
    this->adc_volume_pref_ = this->adc_volume_number_->make_entity_preference<float>();
    if (this->adc_volume_pref_.load(&value))
      this->adc_volume_reg_ = volume_db_to_reg(value);
  }
  if (this->pga_gain_number_ != nullptr) {
    this->pga_gain_pref_ = this->pga_gain_number_->make_entity_preference<float>();
    if (this->pga_gain_pref_.load(&value))
      this->pga_gain_ = static_cast<ES8311PgaGain>(clamp((int) lroundf(value / 3.0f), 0, (int) ES8311_PGA_GAIN_30DB));
  }
  if (this->mic_gain_number_ != nullptr) {
    this->mic_gain_pref_ = this->mic_gain_number_->make_entity_preference<float>();
    if (this->mic_gain_pref_.load(&value))
      this->mic_gain_ = static_cast<ES8311MicGain>(clamp((int) lroundf(value / 6.0f), 0, (int) ES8311_MIC_GAIN_42DB));
  }
#endif
#ifdef USE_ES8311_SWITCH
  // Switches use the standard restore_mode of the switch component
  if (this->alc_switch_ != nullptr) {
    auto state = this->alc_switch_->get_initial_state_with_restore_mode();
    if (state.has_value()) {
      this->alc_.configured = true;
      this->alc_.enabled = *state;
    }
  }
  if (this->adc_automute_switch_ != nullptr) {
    auto state = this->adc_automute_switch_->get_initial_state_with_restore_mode();
    if (state.has_value()) {
      this->automute_.configured = true;
      this->automute_.enabled = *state;
    }
  }
  if (this->dac_drc_switch_ != nullptr) {
    auto state = this->dac_drc_switch_->get_initial_state_with_restore_mode();
    if (state.has_value()) {
      this->drc_.configured = true;
      this->drc_.enabled = *state;
    }
  }
#endif
}

void ES8311::publish_entity_states_() {
#ifdef USE_ES8311_NUMBER
  if (this->dac_volume_number_ != nullptr)
    this->dac_volume_number_->publish_state((this->dac_volume_reg_ - (int) ES8311_VOLUME_0DB) * 0.5f);
  if (this->adc_volume_number_ != nullptr)
    this->adc_volume_number_->publish_state(this->adc_volume_db());
  if (this->pga_gain_number_ != nullptr)
    this->pga_gain_number_->publish_state(static_cast<float>(this->pga_gain_) * 3.0f);
  if (this->mic_gain_number_ != nullptr)
    this->mic_gain_number_->publish_state(static_cast<float>(this->mic_gain_) * 6.0f);
#endif
#ifdef USE_ES8311_SWITCH
  if (this->alc_switch_ != nullptr)
    this->alc_switch_->publish_state(this->alc_.configured && this->alc_.enabled);
  if (this->adc_automute_switch_ != nullptr)
    this->adc_automute_switch_->publish_state(this->automute_.configured && this->automute_.enabled);
  if (this->dac_drc_switch_ != nullptr)
    this->dac_drc_switch_->publish_state(this->drc_.configured && this->drc_.enabled);
#endif
}

///////////////////////////
// Register configuration //
///////////////////////////

uint8_t ES8311::calculate_resolution_value(ES8311Resolution resolution) {
  switch (resolution) {
    case ES8311_RESOLUTION_16:
      return (3 << 2);
    case ES8311_RESOLUTION_18:
      return (2 << 2);
    case ES8311_RESOLUTION_20:
      return (1 << 2);
    case ES8311_RESOLUTION_24:
      return (0 << 2);
    case ES8311_RESOLUTION_32:
      return (4 << 2);
    default:
      return 0;
  }
}

/// Encodes the MCLK pre-multiplier for REG02 bits 3-4. The coefficient table stores the multiplier as the factor
/// itself (1, 2, 4 or 8), while the register takes 0, 1, 2 or 3 (ES8311 datasheet, register 0x02 MULT_PRE).
static uint8_t encode_pre_mult(uint8_t pre_mult) {
  switch (pre_mult) {
    case 2:
      return 1;
    case 4:
      return 2;
    case 8:
      return 3;
    default:
      return 0;
  }
}

const ES8311Coefficient *ES8311::get_coefficient(uint32_t mclk, uint32_t rate) {
  for (const auto &coefficient : ES8311_COEFFICIENTS) {
    if (coefficient.mclk == mclk && coefficient.rate == rate)
      return &coefficient;
  }
  return nullptr;
}

bool ES8311::configure_clock_() {
  // Register 0x01: select clock source for internal MCLK and determine its frequency
  uint8_t reg01 = 0x3F;  // Enable all clocks

  uint32_t mclk_frequency = this->sample_frequency_ * this->mclk_multiple_;
  if (!this->use_mclk_) {
    reg01 |= BIT(7);  // Use SCLK
    mclk_frequency = this->sample_frequency_ * (int) this->resolution_out_ * 2;
  }
  if (this->mclk_inverted_) {
    reg01 |= BIT(6);  // Invert MCLK pin
  }
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG01_CLK_MANAGER, reg01));

  // Get clock coefficients from coefficient table
  auto *coefficient = get_coefficient(mclk_frequency, this->sample_frequency_);
  if (coefficient == nullptr) {
    ESP_LOGE(TAG, "Unable to configure sample rate %" PRIu32 "Hz with %" PRIu32 "Hz MCLK", this->sample_frequency_,
             mclk_frequency);
    return false;
  }

  // Register 0x02
  ES8311_ERROR_CHECK(
      this->update_register(ES8311_REG02_CLK_MANAGER, 0xF8,
                            ((coefficient->pre_div - 1) << 5) | (encode_pre_mult(coefficient->pre_mult) << 3)));

  // Register 0x03
  const uint8_t reg03 = (coefficient->fs_mode << 6) | coefficient->adc_osr;
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG03_CLK_MANAGER, reg03));

  // Register 0x04
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG04_CLK_MANAGER, coefficient->dac_osr));

  // Register 0x05
  const uint8_t reg05 = ((coefficient->adc_div - 1) << 4) | (coefficient->dac_div - 1);
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG05_CLK_MANAGER, reg05));

  // Register 0x06
  uint8_t reg06 = coefficient->bclk_div < 19 ? coefficient->bclk_div - 1 : coefficient->bclk_div;
  if (this->sclk_inverted_)
    reg06 |= BIT(5);
  ES8311_ERROR_CHECK(this->update_register(ES8311_REG06_CLK_MANAGER, BIT(5) | 0x1F, reg06));

  // Register 0x07
  ES8311_ERROR_CHECK(this->update_register(ES8311_REG07_CLK_MANAGER, 0x3F, coefficient->lrck_h));

  // Register 0x08
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG08_CLK_MANAGER, coefficient->lrck_l));

  // Successfully configured the clock
  return true;
}

bool ES8311::configure_format_() {
  // Slave mode: BCLK and LRCK are provided by the ESP32
  ES8311_ERROR_CHECK(this->update_register(ES8311_REG00_RESET, BIT(6), 0));

  // Bit 5: LRCK polarity, bits [4:2]: word length, bits [1:0]: format
  uint8_t sdp = this->i2s_format_ & 0x03;
  if (this->lrclk_inverted_)
    sdp |= BIT(5);

  // Configure SDP in (DAC)
  uint8_t reg09 = sdp | calculate_resolution_value(this->resolution_in_);
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG09_SDPIN, reg09));

  // Configure SDP out (ADC)
  uint8_t reg0a = sdp | calculate_resolution_value(this->resolution_out_);
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG0A_SDPOUT, reg0a));

  // Successfully configured the format
  return true;
}

bool ES8311::configure_mic_() {
  // Bit 6: PDM digital microphone, bit 4: line input select, bits [3:0]: analog PGA gain
  uint8_t reg14 = BIT(4) | (this->pga_gain_ & 0x0F);
  if (this->use_mic_) {
    reg14 |= BIT(6);  // Enable PDM digital microphone
  }
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG14_SYSTEM, reg14));

  ES8311_ERROR_CHECK(this->update_register(ES8311_REG16_ADC, 0x07, this->mic_gain_));  // ADC gain scale up
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG17_ADC, this->adc_volume_reg_));       // ADC digital volume

  // Successfully configured the microphones
  return true;
}

bool ES8311::configure_alc_() {
  if (!this->alc_.configured && !this->automute_.configured)
    return true;  // keep the chip defaults

  // Register 0x18: bit 7 ALC enable, bit 6 automute enable, bits [3:0] ALC window size
  uint8_t reg18 = 0;
  if (this->alc_.configured) {
    if (this->alc_.enabled)
      reg18 |= BIT(7);
    reg18 |= this->alc_.window_size;
  }
  if (this->automute_.configured && this->automute_.enabled)
    reg18 |= BIT(6);
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG18_ADC, reg18));

  if (this->alc_.configured) {
    // Register 0x19: bits [7:4] ALC max level, bits [3:0] ALC min level
    ES8311_ERROR_CHECK(this->write_byte(ES8311_REG19_ADC, (this->alc_.max_level << 4) | this->alc_.min_level));
  }

  if (this->automute_.configured) {
    // Register 0x1A: bits [7:4] automute window size, bits [3:0] noise gate threshold
    ES8311_ERROR_CHECK(
        this->write_byte(ES8311_REG1A_ADC, (this->automute_.window_size << 4) | this->automute_.noise_gate));
    // Register 0x1B: bits [7:5] automute volume
    ES8311_ERROR_CHECK(this->update_register(ES8311_REG1B_ADC, 0xE0, this->automute_.volume << 5));
  }

  return true;
}

bool ES8311::configure_adc_data_select_() {
  // Register 0x44: bit 7 ADC to DAC loopback, bits [6:4] ADC serial data selection
  uint8_t reg44 = (this->adc_data_select_ & 0x07) << 4;
  if (this->adc_to_dac_loopback_)
    reg44 |= BIT(7);
  return this->update_register(ES8311_REG44_GPIO, 0xF0, reg44);
}

bool ES8311::configure_dac_() {
  if (this->drc_.configured) {
    // Register 0x34: bit 7 DRC enable, bits [3:0] DRC window size
    uint8_t reg34 = this->drc_.window_size;
    if (this->drc_.enabled)
      reg34 |= BIT(7);
    ES8311_ERROR_CHECK(this->write_byte(ES8311_REG34_DAC, reg34));
    // Register 0x35: bits [7:4] DRC max level, bits [3:0] DRC min level
    ES8311_ERROR_CHECK(this->write_byte(ES8311_REG35_DAC, (this->drc_.max_level << 4) | this->drc_.min_level));
  }

  // Register 0x37: bits [7:4] ramp rate, bit 3 bypass DAC equalizer
  ES8311_ERROR_CHECK(this->write_byte(ES8311_REG37_DAC, (this->dac_ramp_rate_ << 4) | BIT(3)));

  return true;
}

bool ES8311::set_mute_state_(bool mute_state) {
  this->is_muted_ = mute_state;
  const uint8_t mask = BIT(6) | BIT(5);
  return this->update_register(ES8311_REG31_DAC, mask, mute_state ? mask : 0);
}

}  // namespace esphome::es8311
