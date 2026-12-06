#pragma once

#include <vector>

#include "protocol.h"
#include "queue.h"
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/defines.h"
#include "esphome/core/preferences.h"
#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif
#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

namespace esphome::siedle_in_home_bus
{

    class SiedleInHomeBusListener
    {
        public:
            virtual ~SiedleInHomeBusListener() = default;
            void set_auto_off_ms(uint32_t ms) { this->auto_off_ms_ = ms; }
            virtual void on_message(const SiedleInHomeBusMessage &msg) = 0;
            virtual void on_loop() {}

        protected:
            uint32_t auto_off_ms_{0};
            uint32_t auto_off_timer_{0};
    };

    struct SiedleInHomeBusStore
    {
        static void gpio_intr(SiedleInHomeBusStore *arg);
        static void timer_intr(SiedleInHomeBusStore *arg);

        ISRInternalGPIOPin carrier_pin;
        ISRInternalGPIOPin rx_pin;
        ISRInternalGPIOPin load_pin;
        ISRInternalGPIOPin tx_pin;

        enum BusStatus : uint8_t { IDLE, RECEIVING, SENDING, TERMINATING };
        volatile BusStatus status{IDLE};
        volatile uint32_t transferred_msg{0};
        volatile uint8_t bits_left{0};
        volatile uint8_t bit_ticks_left{0};
        volatile uint8_t aborted_at_bit{0};

        QueueHandle_t receive_queue{nullptr};
        esp_timer_handle_t bus_timer{nullptr};
    };

    struct SiedleInHomeBusSettings
    {
        uint8_t entrance_address{ADDRESS_ANY};
        uint8_t second_entrance_address{ADDRESS_ANY};
    };

    class SiedleInHomeBusComponent : public Component
    {
#ifdef USE_NUMBER
        SUB_NUMBER(entrance_address);
        SUB_NUMBER(second_entrance_address);
#endif
#ifdef USE_TEXT_SENSOR
        SUB_TEXT_SENSOR(bus_message);
#endif

        public:
            void set_carrier_pin(InternalGPIOPin *pin) { this->carrier_pin_ = pin; }
            void set_rx_pin(InternalGPIOPin *pin) { this->rx_pin_ = pin; }
            void set_load_pin(InternalGPIOPin *pin) { this->load_pin_ = pin; }
            void set_tx_pin(InternalGPIOPin *pin) { this->tx_pin_ = pin; }
            void set_dump(bool dump) { this->dump_ = dump; }

            // Runtime settings, ADDRESS_ANY (255) = not set
            void set_entrance_address(uint8_t address) { this->entrance_address_ = address; }
            void set_second_entrance_address(uint8_t address) { this->second_entrance_address_ = address; }
            uint8_t get_entrance_address() const { return this->entrance_address_; }
            uint8_t get_second_entrance_address() const { return this->second_entrance_address_; }
            void save_preferences();

            float get_setup_priority() const override { return setup_priority::BUS; }
            void setup() override;
            void loop() override;
            void dump_config() override;

            void register_listener(SiedleInHomeBusListener *listener);
            void send_message(const SiedleInHomeBusMessage &msg);

            template<typename F> void add_on_message_callback(F &&callback)
            {
                this->message_callback_.add(std::forward<F>(callback));
            }

        protected:
            InternalGPIOPin *carrier_pin_{nullptr};
            InternalGPIOPin *rx_pin_{nullptr};
            InternalGPIOPin *load_pin_{nullptr};
            InternalGPIOPin *tx_pin_{nullptr};
            bool dump_{false};

            ESPPreferenceObject pref_;
            uint8_t entrance_address_{ADDRESS_ANY};
            uint8_t second_entrance_address_{ADDRESS_ANY};

            SiedleInHomeBusStore store_{};
            std::vector<SiedleInHomeBusListener *> listeners_;
            FixedQueue<uint32_t, 4> send_queue_;

            void internal_send_message(uint32_t raw);

            LazyCallbackManager<void(SiedleInHomeBusMessage)> message_callback_{};
    };

    static SiedleInHomeBusComponent *global_siedle_in_home_bus = nullptr;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

}  // namespace esphome::siedle_in_home_bus
