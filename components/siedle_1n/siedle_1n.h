#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#ifdef USE_SIEDLE_1N_ADC
#include "esphome/components/adc/adc_sensor.h"
#endif

#include <vector>

namespace esphome::siedle_1n
{
    // State of the call line (terminal 7 against terminal 1).
    // Siedle 1+n is not a bus and carries no data. The door station signals a door call
    // with the line voltage: around 15 to 18 V DC idle, around 24 V DC while the bell
    // button is pressed. The line is read either through a detection circuit on a GPIO
    // or by sampling the line voltage with an ADC and comparing it with two thresholds.
    // Siedle 6+n signals the door call with 12 V AC on terminal 7 instead. The samples
    // then alternate between both levels, which is bridged with the hold time.
    enum LineState : uint8_t
    {
        LINE_STATE_UNKNOWN = 0,
        LINE_STATE_IDLE,
        LINE_STATE_DOOR_CALL,
    };

    const char *line_state_to_string(LineState state);

    class Siedle1nListener
    {
        public:
            virtual void on_line_state(LineState state) = 0;
    };

    class Siedle1nComponent final : public PollingComponent
    {
        public:
            void setup() override;
            void update() override;
            void dump_config() override;
            float get_setup_priority() const override { return setup_priority::DATA; }

            void set_pin(GPIOPin *pin) { this->pin_ = pin; }
#ifdef USE_SIEDLE_1N_ADC
            void set_adc(adc::ADCSensor *adc) { this->adc_ = adc; }
#endif
            void set_voltage_multiplier(float multiplier) { this->voltage_multiplier_ = multiplier; }
            void set_voltage_offset(float offset) { this->voltage_offset_ = offset; }
            void set_idle_voltage(float voltage) { this->idle_voltage_ = voltage; }
            void set_call_voltage(float voltage) { this->call_voltage_ = voltage; }
            void set_debounce_samples(uint8_t samples) { this->debounce_samples_ = samples; }
            void set_hold_time(uint32_t ms) { this->hold_time_ms_ = ms; }

            LineState get_line_state() const { return this->state_; }

            // Last sampled line voltage in V, NAN when a GPIO is used
            float get_line_voltage() const { return this->line_voltage_; }

            void register_listener(Siedle1nListener *listener) { this->listeners_.push_back(listener); }

            template<typename F> void add_door_call_callback(F &&callback)
            {
                this->door_call_callback_.add(std::forward<F>(callback));
            }

        protected:
            LineState read_state_();
            void set_state_(LineState state);

            GPIOPin *pin_{nullptr};
#ifdef USE_SIEDLE_1N_ADC
            adc::ADCSensor *adc_{nullptr};
#endif
            float voltage_multiplier_{1.0f};
            float voltage_offset_{0.0f};
            float idle_voltage_{19.5f};
            float call_voltage_{21.5f};
            float line_voltage_{NAN};
            uint8_t debounce_samples_{3};

            LineState state_{LINE_STATE_UNKNOWN};
            LineState candidate_{LINE_STATE_UNKNOWN};
            uint8_t candidate_count_{0};

            // Pulsating call signals (hold_time)
            uint32_t hold_time_ms_{0};
            uint32_t last_call_ms_{0};
            uint8_t call_samples_{0};

            std::vector<Siedle1nListener *> listeners_{};
            LazyCallbackManager<void()> door_call_callback_{};
    };

    class DoorCallTrigger : public Trigger<>
    {
        public:
            explicit DoorCallTrigger(Siedle1nComponent *parent)
            {
                parent->add_door_call_callback([this]() { this->trigger(); });
            }
    };
}
