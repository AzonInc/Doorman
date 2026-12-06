#pragma once

#include <deque>
#include <vector>

#include "protocol.h"

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/gpio.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/preferences.h"

#ifdef USE_BINARY_SENSOR
#include "esphome/components/binary_sensor/binary_sensor.h"
#endif
#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif

namespace esphome::scs_bus
{
    // SCS bus (BTicino / Legrand, Tegui door entry systems)
    //
    // Physical layer (MrMarble/tegui-bus-protocol, krahabb/esphome scs_bridge):
    //   - idle ~26-28 V, a pulse pulls the bus down by ~5-6 V for ~34 us
    //   - 9600 baud, one bit = 104.17 us, bit 0 = pulse at the start of the bit, bit 1 = no pulse
    //   - byte: start bit (pulse), 8 data bits LSB first, stop bit (no pulse)
    //   - gaps between bytes are arbitrary, every byte resyncs on its start pulse
    //   - door entry systems send every frame 3x, ~10.8 ms apart
    //
    // Hardware (Doorman core board 2.3.0):
    //   rx_pin: comparator U5 output, low during a bus pulse -> inverted
    //   tx_pin: Q4 IRLML0040 + 100 R, high = bus loaded

    static constexpr uint32_t PULSE_MIN_US = 10;
    static constexpr uint32_t PULSE_MAX_US = 80;

    class SCSBusBaseListener
    {
        public:
            virtual ~SCSBusBaseListener() = default;

            template<typename T> void set_telegram(T telegram) { this->telegram_ = telegram; }
            template<typename T> void set_type(T type) { this->type_ = type; }
            template<typename T> void set_address(T address) { this->address_ = address; }
            template<typename T> void set_payload(T payload) { this->payload_ = payload; }

            void set_auto_reset(uint32_t auto_reset) { this->auto_reset_ = auto_reset; }

            bool matches(const TelegramData &telegram_data);

            uint32_t timer_{0};
            uint32_t auto_reset_{0};

            TemplatableValue<uint32_t> telegram_{};
            TemplatableValue<TelegramType> type_{};
            TemplatableValue<uint16_t> address_{};
            TemplatableValue<uint8_t> payload_{};
    };

#ifdef USE_BINARY_SENSOR
    class SCSBusBinarySensorListener : public SCSBusBaseListener
    {
        public:
            virtual void turn_on(uint32_t *timer, uint32_t auto_reset) {};
            virtual void turn_off(uint32_t *timer) {};
    };
#endif

    // Other components (scs_bus_device) that want every received telegram
    class SCSBusRemoteListener
    {
        public:
            virtual ~SCSBusRemoteListener() = default;
            virtual void on_telegram(const TelegramData &telegram_data) = 0;
    };

    // Shared between interrupt and loop()
    struct SCSBusComponentStore
    {
        static void gpio_intr(SCSBusComponentStore *arg);

        static constexpr uint16_t BUFFER_SIZE = 512;  // power of 2

        ISRInternalGPIOPin rx_pin;

        // Start times of valid pulses (ring buffer, writer: ISR, reader: loop)
        volatile uint32_t pulses[BUFFER_SIZE]{};
        volatile uint16_t head{0};
        volatile uint16_t tail{0};
        volatile bool overflow{false};

        volatile uint32_t pulse_start{0};
        volatile uint32_t last_edge{0};
        volatile bool in_pulse{false};
        // Own pulses are not counted as received data while sending
        volatile bool sending{false};
    };

    struct SCSBusSettings
    {
        uint16_t entrance_address{ADDRESS_ANY};
        uint16_t second_entrance_address{ADDRESS_ANY};
    };

    class SCSBusComponent : public Component
    {
#ifdef USE_NUMBER
        SUB_NUMBER(entrance_address);
        SUB_NUMBER(second_entrance_address);
#endif
#ifdef USE_TEXT_SENSOR
        SUB_TEXT_SENSOR(bus_telegram);
#endif

        public:
            void set_rx_pin(InternalGPIOPin *pin) { this->rx_pin_ = pin; }
            void set_tx_pin(InternalGPIOPin *pin) { this->tx_pin_ = pin; }
            void set_repeat(uint8_t repeat) { this->repeat_ = repeat; }
            void set_repeat_interval(uint32_t us) { this->repeat_interval_us_ = us; }
            void set_bus_idle_time(uint32_t us) { this->bus_idle_us_ = us; }
            void set_pulse_width(uint32_t us) { this->pulse_width_us_ = us; }
            void set_repeat_filter(uint32_t ms) { this->repeat_filter_ms_ = ms; }

            // Runtime settings, ADDRESS_ANY (65535) = not set
            void set_entrance_address(uint16_t address) { this->entrance_address_ = address; }
            void set_second_entrance_address(uint16_t address) { this->second_entrance_address_ = address; }
            uint16_t get_entrance_address() const { return this->entrance_address_; }
            uint16_t get_second_entrance_address() const { return this->second_entrance_address_; }
            void save_preferences();

            float get_setup_priority() const override { return setup_priority::BUS; }
            void setup() override;
            void dump_config() override;
            void loop() override;

            // Send a named command. payload < 0 uses the default parameter of the type.
            // open_door is followed by open_door_release, like the original devices do.
            void send_telegram(TelegramType type, uint16_t address, int16_t payload = -1, uint8_t repeat = 0);
            // Send a standard frame, e.g. 0x96A06FA4
            void send_telegram(uint32_t telegram, uint8_t repeat = 0);
            void send_telegram(const TelegramData &telegram_data, uint8_t repeat = 0);
            // Send any payload (start byte, checksum and end byte are added), e.g. extended frames
            void send_payload(const std::vector<uint8_t> &payload, uint8_t repeat = 0);

            #ifdef USE_BINARY_SENSOR
            void register_listener(SCSBusBinarySensorListener *listener);
            #endif

            void register_remote_listener(SCSBusRemoteListener *listener) { this->remote_listeners_.push_back(listener); }

            #ifdef USE_SCS_BUS_RECEIVED_TELEGRAM_CALLBACK
            template<typename F> void add_received_telegram_callback(F &&callback)
            {
                this->received_telegram_callback_.add(std::forward<F>(callback));
            }
            #endif

        protected:
            struct TxJob
            {
                std::vector<uint8_t> frame;
                uint8_t remaining;
                uint8_t retries;
                uint32_t next_us;
                bool first;
            };

            void process_pulses_();
            void decode_burst_();
            void parse_bytes_(const std::vector<uint8_t> &bytes, const std::vector<bool> &valid);
            void received_telegram_(const TelegramData &telegram_data);

            void process_tx_();
            bool transmit_frame_(const std::vector<uint8_t> &frame);
            bool wait_until_(uint32_t target_us, bool check_collision);
            static uint32_t bit_offset_us_(uint8_t bit) { return (bit * 104167UL + 500UL) / 1000UL; }

            InternalGPIOPin *rx_pin_{nullptr};
            InternalGPIOPin *tx_pin_{nullptr};
            SCSBusComponentStore store_;

            uint8_t repeat_{3};
            uint32_t repeat_interval_us_{10800};
            uint32_t bus_idle_us_{4000};
            uint32_t pulse_width_us_{34};
            uint32_t repeat_filter_ms_{100};

            std::vector<uint32_t> burst_;
            std::vector<uint8_t> last_frame_;
            uint32_t last_frame_ms_{0};

            ESPPreferenceObject pref_;
            uint16_t entrance_address_{ADDRESS_ANY};
            uint16_t second_entrance_address_{ADDRESS_ANY};

            std::vector<SCSBusRemoteListener *> remote_listeners_{};

            std::deque<TxJob> tx_queue_;
            HighFrequencyLoopRequester high_freq_;

            #ifdef USE_BINARY_SENSOR
            std::vector<SCSBusBinarySensorListener *> listeners_{};
            #endif

            #ifdef USE_SCS_BUS_RECEIVED_TELEGRAM_CALLBACK
            CallbackManager<void(TelegramData)> received_telegram_callback_{};
            #endif
    };
}
