#pragma once

#include "esphome/components/audio_dac/audio_dac.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/core/component.h"

namespace esphome {
namespace es8374 {

/// Microphone PGA gain in 3 dB steps (register 0x22)
enum ES8374MicGain : uint8_t {
  ES8374_MIC_GAIN_0DB = 0,
  ES8374_MIC_GAIN_3DB,
  ES8374_MIC_GAIN_6DB,
  ES8374_MIC_GAIN_9DB,
  ES8374_MIC_GAIN_12DB,
  ES8374_MIC_GAIN_15DB,
  ES8374_MIC_GAIN_18DB,
  ES8374_MIC_GAIN_21DB,
  ES8374_MIC_GAIN_24DB,
};

/// Analog input pair routed to the ADC (register 0x21 bits [5:4])
enum ES8374AdcInput : uint8_t {
  ES8374_ADC_INPUT_1 = 1,  // LIN1 / RIN1
  ES8374_ADC_INPUT_2 = 2,  // LIN2 / RIN2
};

enum ES8374Resolution : uint8_t {
  ES8374_RESOLUTION_16 = 16,
  ES8374_RESOLUTION_18 = 18,
  ES8374_RESOLUTION_20 = 20,
  ES8374_RESOLUTION_24 = 24,
  ES8374_RESOLUTION_32 = 32
};

class ES8374 : public audio_dac::AudioDac, public Component, public i2c::I2CDevice {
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
  /// @param volume floating point between 0.0 (-96 dB) and 1.0 (0 dB)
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
  // ES8374 configuration setters //
  //////////////////////////////////

  void set_bits_per_sample(ES8374Resolution resolution) {
    this->resolution_in_ = resolution;
    this->resolution_out_ = resolution;
  }
  void set_sample_frequency(uint32_t sample_frequency) { this->sample_frequency_ = sample_frequency; }
  void set_adc_input(ES8374AdcInput input) { this->adc_input_ = input; }
  void set_differential_input(bool differential) { this->differential_input_ = differential; }
  void set_speaker_output(bool enable) { this->speaker_output_ = enable; }
  void set_mono_output(bool enable) { this->mono_output_ = enable; }

  /// @brief Sets the microphone PGA gain. Written to the codec immediately once setup has run.
  void set_mic_gain(ES8374MicGain mic_gain);

  /// @brief Sets the ADC digital volume
  /// @param volume floating point between 0.0 (-96 dB) and 1.0 (0 dB)
  /// @return True if successful and false otherwise
  bool set_adc_volume(float volume);

 protected:
  /// @brief Computes the register value for the configured resolution (bits per sample)
  static uint8_t calculate_resolution_value(ES8374Resolution resolution);

  /// @brief Configures the PLL, the clock manager and the clock dividers
  bool configure_clock_();

  /// @brief Configures the serial data port (I2S format and word length) for ADC and DAC
  bool configure_format_();

  /// @brief Configures the analog input, the differential PGA and the microphone gain
  bool configure_mic_();

  /// @brief Configures the analog output paths (MONOOUT and class-D speaker)
  bool configure_output_();

  /// @brief Powers up the ADC and DAC paths after configuration
  bool start_();

  /// @brief Mutes or unmutes the DAC audio out
  bool set_mute_state_(bool mute_state);

  /// @brief Read-modify-write helper: clears the bits in mask and sets the bits in value
  bool update_bits_(uint8_t reg, uint8_t mask, uint8_t value);

  ES8374MicGain mic_gain_{ES8374_MIC_GAIN_15DB};
  ES8374AdcInput adc_input_{ES8374_ADC_INPUT_1};
  bool differential_input_{true};
  bool speaker_output_{true};
  bool mono_output_{true};

  uint32_t mclk_multiple_{256};       // MCLK frequency is sample rate * mclk_multiple_
  uint32_t sample_frequency_{16000};  // in Hz
  ES8374Resolution resolution_in_{ES8374_RESOLUTION_16};
  ES8374Resolution resolution_out_{ES8374_RESOLUTION_16};

  bool setup_done_{false};
};

}  // namespace es8374
}  // namespace esphome
