#pragma once

#include <cstdint>

namespace esphome {
namespace es8374 {

// ES8374 register map. Names follow the ES8374 user guide and the Espressif reference driver.
static const uint8_t ES8374_REG00_RESET = 0x00;          // Chip reset / chip state machine start (bit 7)
static const uint8_t ES8374_REG01_CLOCK_MANAGER = 0x01;  // Clock enables
static const uint8_t ES8374_REG06_LRCK_DIV_H = 0x06;     // LRCK divider (MCLK / LRCK), high byte
static const uint8_t ES8374_REG07_LRCK_DIV_L = 0x07;     // LRCK divider, low byte
static const uint8_t ES8374_REG08_CLASSD_DIV = 0x08;     // Class-D clock divider
static const uint8_t ES8374_REG09_PLL_CTRL = 0x09;       // PLL reset / enable
static const uint8_t ES8374_REG0A_PLL_N_H = 0x0A;        // PLL N (high)
static const uint8_t ES8374_REG0B_PLL_N = 0x0B;          // PLL N
static const uint8_t ES8374_REG0C_PLL_K_H = 0x0C;        // PLL K [23:16]
static const uint8_t ES8374_REG0D_PLL_K_M = 0x0D;        // PLL K [15:8]
static const uint8_t ES8374_REG0E_PLL_K_L = 0x0E;        // PLL K [7:0]
static const uint8_t ES8374_REG0F_MASTER_MODE = 0x0F;    // Bit 7: master/slave, bits [4:0]: BCLK divider
static const uint8_t ES8374_REG10_ADC_SDP = 0x10;        // ADC serial port: bits [7:6] stop, [4:2] word length, [1:0] format
static const uint8_t ES8374_REG11_DAC_SDP = 0x11;        // DAC serial port: same layout as REG10
static const uint8_t ES8374_REG12_TIMING1 = 0x12;        // Timing
static const uint8_t ES8374_REG13_TIMING2 = 0x13;        // Timing
static const uint8_t ES8374_REG14_ANALOG_SYSTEM = 0x14;  // Analog reference / bias
static const uint8_t ES8374_REG15_ANALOG_POWER = 0x15;   // Analog power down bits (bit 5: DAC)
static const uint8_t ES8374_REG1A_MONOOUT = 0x1A;        // MONOOUT mixer: bit 6 line in, bit 5 enable, bit 3 mute
static const uint8_t ES8374_REG1B_MONOOUT_GAIN = 0x1B;   // MONOOUT gain
static const uint8_t ES8374_REG1C_SPK_MIXER = 0x1C;      // Speaker mixer: bit 7 DAC, bit 6 line in
static const uint8_t ES8374_REG1D_SPK_CTRL = 0x1D;       // Speaker control: bit 4 mute
static const uint8_t ES8374_REG1E_SPK_CLASSD = 0x1E;     // Class-D control: bit 7 enable
static const uint8_t ES8374_REG1F_SPK_GAIN = 0x1F;       // Speaker gain
static const uint8_t ES8374_REG21_ADC_INPUT = 0x21;      // ADC input: bits [7:6] power down, [5:4] input, bit 2 differential PGA
static const uint8_t ES8374_REG22_ADC_PGA_GAIN = 0x22;   // Microphone PGA gain (3 dB steps, low and high nibble)
static const uint8_t ES8374_REG24_ADC_CTRL = 0x24;       // ADC control
static const uint8_t ES8374_REG25_ADC_VOLUME = 0x25;     // ADC digital volume (0 = 0 dB, -0.5 dB steps)
static const uint8_t ES8374_REG28_ALC = 0x28;            // ALC control
static const uint8_t ES8374_REG36_DAC_CTRL = 0x36;       // DAC control: bit 5 mute
static const uint8_t ES8374_REG37_DAC_CTRL2 = 0x37;      // DAC control
static const uint8_t ES8374_REG38_DAC_VOLUME = 0x38;     // DAC digital volume (0 = 0 dB, 192 = -96 dB, -0.5 dB steps)
static const uint8_t ES8374_REG6D_GPIO = 0x6D;           // GPIO function select
static const uint8_t ES8374_REG6F_PLL_MODE = 0x6F;       // PLL mode
static const uint8_t ES8374_REG71_AUTOMUTE = 0x71;       // Automute
static const uint8_t ES8374_REG72_PLL_MODE2 = 0x72;      // PLL mode
static const uint8_t ES8374_REG73_MISC = 0x73;           // Misc

// Register 0x25 / 0x38 value for the lowest digital volume (-96 dB)
static const uint8_t ES8374_VOLUME_MIN = 192;

// Register 0x0F bits [4:0]: BCLK divider ratios in register encoding order (index = register value)
static const uint8_t ES8374_BCLK_DIV_TABLE[] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
                                               16, 17, 18, 20, 22, 24, 25, 30, 32, 33, 34, 36, 44, 48, 66, 72};

}  // namespace es8374
}  // namespace esphome
