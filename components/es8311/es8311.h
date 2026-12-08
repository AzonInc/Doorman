#pragma once

#include "esphome/components/audio_dac/audio_dac.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/preferences.h"
#ifdef USE_ES8311_NUMBER
#include "esphome/components/number/number.h"
#endif
#ifdef USE_ES8311_SWITCH
#include "esphome/components/switch/switch.h"
#endif

namespace esphome::es8311 {

/// ADC digital gain scale, register 0x16 bits [2:0] (6 dB steps)
enum ES8311MicGain {
  ES8311_MIC_GAIN_MIN = -1,
  ES8311_MIC_GAIN_0DB,
  ES8311_MIC_GAIN_6DB,
  ES8311_MIC_GAIN_12DB,
  ES8311_MIC_GAIN_18DB,
  ES8311_MIC_GAIN_24DB,
  ES8311_MIC_GAIN_30DB,
  ES8311_MIC_GAIN_36DB,
  ES8311_MIC_GAIN_42DB,
  ES8311_MIC_GAIN_MAX
};

/// Analog microphone PGA gain, register 0x14 bits [3:0] (3 dB steps)
enum ES8311PgaGain : uint8_t {
  ES8311_PGA_GAIN_0DB = 0,
  ES8311_PGA_GAIN_3DB,
  ES8311_PGA_GAIN_6DB,
  ES8311_PGA_GAIN_9DB,
  ES8311_PGA_GAIN_12DB,
  ES8311_PGA_GAIN_15DB,
  ES8311_PGA_GAIN_18DB,
  ES8311_PGA_GAIN_21DB,
  ES8311_PGA_GAIN_24DB,
  ES8311_PGA_GAIN_27DB,
  ES8311_PGA_GAIN_30DB,
};

/// Serial data port format, registers 0x09 / 0x0A bits [1:0]
enum ES8311I2SFormat : uint8_t {
  ES8311_I2S_FORMAT_I2S = 0,
  ES8311_I2S_FORMAT_LEFT_JUSTIFIED = 1,
  ES8311_I2S_FORMAT_DSP = 3,
};

/// ADC serial data output selection, register 0x44 bits [6:4]
enum ES8311AdcDataSelect : uint8_t {
  ES8311_ADC_DATA_SELECT_ADC = 0,           // L = ADC, R = ADC
  ES8311_ADC_DATA_SELECT_DAC_LEFT_ADC = 4,  // L = DAC playback (AEC reference), R = ADC
};

enum ES8311Resolution : uint8_t {
  ES8311_RESOLUTION_16 = 16,
  ES8311_RESOLUTION_18 = 18,
  ES8311_RESOLUTION_20 = 20,
  ES8311_RESOLUTION_24 = 24,
  ES8311_RESOLUTION_32 = 32
};

struct ES8311Coefficient {
  uint32_t mclk;     // mclk frequency
  uint32_t rate;     // sample rate
  uint8_t pre_div;   // the pre divider with range from 1 to 8
  uint8_t pre_mult;  // the pre multiplier with x1, x2, x4 and x8 selection
  uint8_t adc_div;   // adcclk divider
  uint8_t dac_div;   // dacclk divider
  uint8_t fs_mode;   // single speed (0) or double speed (1)
  uint8_t lrck_h;    // adc lrck divider and dac lrck divider
  uint8_t lrck_l;    //
  uint8_t bclk_div;  // sclk divider
  uint8_t adc_osr;   // adc osr
  uint8_t dac_osr;   // dac osr
};

/// Level controller settings shared by the ADC ALC (registers 0x18 / 0x19) and the DAC DRC (0x34 / 0x35).
/// The level and window values are raw register values, see the ES8311 datasheet.
struct ES8311LevelControl {
  bool configured{false};
  bool enabled{false};
  uint8_t max_level{8};
  uint8_t min_level{4};
  uint8_t window_size{6};
};

/// ADC automute (noise gate) settings, registers 0x18 bit 6, 0x1A and 0x1B
struct ES8311Automute {
  bool configured{false};
  bool enabled{false};
  uint8_t noise_gate{8};
  uint8_t window_size{6};
  uint8_t volume{0};
};

class ES8311 final : public audio_dac::AudioDac, public Component, public i2c::I2CDevice {
#ifdef USE_ES8311_NUMBER
  SUB_NUMBER(dac_volume)
  SUB_NUMBER(adc_volume)
  SUB_NUMBER(pga_gain)
  SUB_NUMBER(mic_gain)
#endif
#ifdef USE_ES8311_SWITCH
  SUB_SWITCH(alc)
  SUB_SWITCH(adc_automute)
  SUB_SWITCH(dac_drc)
#endif

 public:
  /////////////////////////
  // Component overrides //
  /////////////////////////

  void setup() override;
  void dump_config() override;

  ////////////////////////
  // AudioDac overrides //
  ////////////////////////

  /// @brief Writes the volume out to the DAC
  /// @param volume floating point between 0.0 and 1.0 (0.75 = 0 dB)
  /// @return True if successful and false otherwise
  bool set_volume(float volume) override;

  /// @brief Gets the current volume out from the DAC
  /// @return floating point between 0.0 and 1.0
  float volume() override;

  /// @brief Disables mute for audio out
  /// @return True if successful and false otherwise
  bool set_mute_off() override { return this->set_mute_state_(false); }

  /// @brief Enables mute for audio out
  /// @return True if successful and false otherwise
  bool set_mute_on() override { return this->set_mute_state_(true); }

  bool is_muted() override { return this->is_muted_; }

  //////////////////////////////////
  // ES8311 configuration setters //
  //////////////////////////////////
  // Setters marked "runtime" write the new value to the codec immediately once setup has run.

  void set_use_mclk(bool use_mclk) { this->use_mclk_ = use_mclk; }
  void set_mclk_multiple(uint32_t mclk_multiple) { this->mclk_multiple_ = mclk_multiple; }
  void set_mclk_inverted(bool inverted) { this->mclk_inverted_ = inverted; }
  void set_sclk_inverted(bool inverted) { this->sclk_inverted_ = inverted; }
  void set_lrclk_inverted(bool inverted) { this->lrclk_inverted_ = inverted; }
  void set_i2s_format(ES8311I2SFormat format) { this->i2s_format_ = format; }
  void set_bits_per_sample(ES8311Resolution resolution) {
    this->resolution_in_ = resolution;
    this->resolution_out_ = resolution;
  }
  void set_sample_frequency(uint32_t sample_frequency) { this->sample_frequency_ = sample_frequency; }
  void set_use_mic(bool use_mic) { this->use_mic_ = use_mic; }

  /// @brief DAC digital volume in dB, -95.5 to +32 dB in 0.5 dB steps (runtime)
  void set_volume_db(float db);

  /// @brief Gets the DAC digital volume in dB
  float volume_db();

  /// @brief Analog microphone PGA gain, 0 to 30 dB in 3 dB steps (runtime)
  void set_pga_gain(ES8311PgaGain pga_gain);

  /// @brief Analog microphone PGA gain in dB, rounded to 3 dB steps (runtime)
  void set_pga_gain_db(float db);

  /// @brief ADC digital gain scale, 0 to 42 dB in 6 dB steps (runtime)
  void set_mic_gain(ES8311MicGain mic_gain);

  /// @brief ADC digital gain scale in dB, rounded to 6 dB steps (runtime)
  void set_mic_gain_db(float db);

  /// @brief ADC digital volume in dB, -95.5 to +32 dB in 0.5 dB steps (runtime)
  void set_adc_volume_db(float db);

  /// @brief Gets the ADC digital volume in dB
  float adc_volume_db() const { return (this->adc_volume_reg_ - 0xBF) * 0.5f; }

  /// @brief ADC digital volume as a fraction, 0.0 to 1.0 where 0.75 = 0 dB (runtime)
  /// @return True if successful and false otherwise
  bool set_adc_volume(float volume);

  /// @brief Gets the ADC digital volume as a fraction, 0.0 to 1.0
  float adc_volume();

  /// @brief Selects which data the ADC serial port outputs, see ES8311AdcDataSelect (runtime)
  void set_adc_data_select(uint8_t select);

  /// @brief Routes the ADC data directly into the DAC (register 0x44 bit 7, test feature) (runtime)
  void set_adc_to_dac_loopback(bool enable);

  /// @brief Configures the ADC automatic level control (runtime)
  void set_alc(bool enabled, uint8_t max_level, uint8_t min_level, uint8_t window_size);

  /// @brief Enables or disables the ADC automatic level control, keeping the level settings (runtime)
  void set_alc_enabled(bool enabled);

  /// @brief Configures the ADC automute / noise gate (runtime)
  void set_adc_automute(bool enabled, uint8_t noise_gate, uint8_t window_size, uint8_t volume);

  /// @brief Enables or disables the ADC automute, keeping the threshold settings (runtime)
  void set_adc_automute_enabled(bool enabled);

  /// @brief Configures the DAC dynamic range control (runtime)
  void set_dac_drc(bool enabled, uint8_t max_level, uint8_t min_level, uint8_t window_size);

  /// @brief Enables or disables the DAC dynamic range control, keeping the level settings (runtime)
  void set_dac_drc_enabled(bool enabled);

  /// @brief DAC volume ramp rate, register 0x37 bits [7:4] (runtime)
  void set_dac_ramp_rate(uint8_t ramp_rate);

  ///////////////////////////////////////////////////
  // Entity callbacks (number / switch)             //
  ///////////////////////////////////////////////////

  void apply_dac_volume(float db);
  void apply_adc_volume(float db);
  void apply_pga_gain(float db);
  void apply_mic_gain(float db);
  void apply_alc(bool state) { this->set_alc_enabled(state); }
  void apply_adc_automute(bool state) { this->set_adc_automute_enabled(state); }
  void apply_dac_drc(bool state) { this->set_dac_drc_enabled(state); }

 protected:
  /// @brief Computes the register value for the configured resolution (bits per sample)
  /// @param resolution bits per sample enum for both audio in and audio out
  /// @return register value
  static uint8_t calculate_resolution_value(ES8311Resolution resolution);

  /// @brief Converts a digital volume in dB to the register value of registers 0x17 / 0x32
  static uint8_t volume_db_to_reg(float db);

  /// @brief Retrieves the appropriate registers values for the configured mclk and rate
  /// @param mclk mlck frequency in Hz
  /// @param rate sample rate frequency in Hz
  /// @return ES8311Coeffecient containing appropriate register values to configure the ES8311 or nullptr if impossible
  static const ES8311Coefficient *get_coefficient(uint32_t mclk, uint32_t rate);

  /// @brief Configures the ES8311 registers for the chosen sample rate
  /// @return True if successful and false otherwise
  bool configure_clock_();

  /// @brief Configures the ES8311 registers for the chosen format and bits per sample
  /// @return True if successful and false otherwise
  bool configure_format_();

  /// @brief Configures the ES8311 microphone registers (input, PGA gain, ADC scale, ADC volume)
  /// @return True if successful and false otherwise
  bool configure_mic_();

  /// @brief Configures ALC and automute (registers 0x18 to 0x1B)
  /// @return True if successful and false otherwise
  bool configure_alc_();

  /// @brief Configures the ADC data selection and loopback (register 0x44)
  /// @return True if successful and false otherwise
  bool configure_adc_data_select_();

  /// @brief Configures DAC DRC, ramp rate and EQ bypass (registers 0x34, 0x35, 0x37)
  /// @return True if successful and false otherwise
  bool configure_dac_();

  /// @brief Loads the restored entity values from flash before the codec is configured
  void load_entity_states_();

  /// @brief Publishes the current codec settings to the configured entities
  void publish_entity_states_();

  /// @brief Mutes or unmute the DAC audio out
  /// @param mute_state True to mute, false to unmute
  /// @return
  bool set_mute_state_(bool mute_state);

  bool use_mic_{false};
  ES8311PgaGain pga_gain_{ES8311_PGA_GAIN_30DB};
  ES8311MicGain mic_gain_{ES8311_MIC_GAIN_42DB};
  uint8_t adc_volume_reg_{0xC8};  // +4.5 dB, 0xBF = 0 dB
  uint8_t dac_volume_reg_{0xBF};  // 0 dB

  ES8311LevelControl alc_;
  ES8311Automute automute_;
  ES8311LevelControl drc_;
  uint8_t dac_ramp_rate_{0};

  uint8_t adc_data_select_{ES8311_ADC_DATA_SELECT_ADC};
  bool adc_to_dac_loopback_{false};

  bool use_mclk_{true};          // true = use dedicated MCLK pin, false = use SCLK
  bool sclk_inverted_{false};    // SCLK is inverted
  bool mclk_inverted_{false};    // MCLK is inverted (ignored if use_mclk_ == false)
  bool lrclk_inverted_{false};   // LRCK polarity is inverted
  uint32_t mclk_multiple_{256};  // MCLK frequency is sample rate * mclk_multiple_ (ignored if use_mclk_ == false)
  ES8311I2SFormat i2s_format_{ES8311_I2S_FORMAT_I2S};

  uint32_t sample_frequency_{16000};  // in Hz
  ES8311Resolution resolution_in_{ES8311_RESOLUTION_16};
  ES8311Resolution resolution_out_{ES8311_RESOLUTION_16};

  bool setup_done_{false};

#ifdef USE_ES8311_NUMBER
  ESPPreferenceObject dac_volume_pref_;
  ESPPreferenceObject adc_volume_pref_;
  ESPPreferenceObject pga_gain_pref_;
  ESPPreferenceObject mic_gain_pref_;
#endif
};

}  // namespace esphome::es8311
