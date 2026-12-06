#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/helpers.h"
#include "esphome/components/voltage_sampler/voltage_sampler.h"

#include <vector>

namespace esphome::siedle_1n
{
    // State of the call line (terminal 7 against terminal 1).
    // The Siedle 1+n system has no telegrams, the door station signals with the line voltage:
    // 18 V DC idle, rises to 24 V DC while the bell button is pressed, then around 15 V DC
    // until the system returns to idle.
    enum LineState : uint8_t
    {
        LINE_STATE_UNKNOWN = 0,
        LINE_STATE_NOT_CONNECTED,
        LINE_STATE_IDLE,
        LINE_STATE_DOOR_CALL,
        LINE_STATE_CALL_ACTIVE,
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

            void set_source(voltage_sampler::VoltageSampler *source) { this->source_ = source; }
            void set_voltage_multiplier(float multiplier) { this->voltage_multiplier_ = multiplier; }
            void set_voltage_offset(float offset) { this->voltage_offset_ = offset; }
            void set_call_voltage(float voltage) { this->call_voltage_ = voltage; }
            void set_busy_voltage(float voltage) { this->busy_voltage_ = voltage; }
            void set_min_voltage(float voltage) { this->min_voltage_ = voltage; }
            void set_debounce_samples(uint8_t samples) { this->debounce_samples_ = samples; }

            float get_call_voltage() const { return this->call_voltage_; }
            float get_busy_voltage() const { return this->busy_voltage_; }
            // Last measured line voltage
            float get_voltage() const { return this->voltage_; }
            LineState get_line_state() const { return this->state_; }
            bool is_call_active() const
            {
                return this->state_ == LINE_STATE_DOOR_CALL || this->state_ == LINE_STATE_CALL_ACTIVE;
            }

            void register_listener(Siedle1nListener *listener) { this->listeners_.push_back(listener); }

            template<typename F> void add_door_call_callback(F &&callback)
            {
                this->door_call_callback_.add(std::forward<F>(callback));
            }

            template<typename F> void add_call_end_callback(F &&callback)
            {
                this->call_end_callback_.add(std::forward<F>(callback));
            }

        protected:
            LineState classify_(float voltage) const;
            void set_state_(LineState state);

            voltage_sampler::VoltageSampler *source_{nullptr};
            float voltage_multiplier_{1.0f};
            float voltage_offset_{0.0f};
            float call_voltage_{21.5f};
            float busy_voltage_{16.5f};
            float min_voltage_{5.0f};
            uint8_t debounce_samples_{2};

            float voltage_{0.0f};
            LineState state_{LINE_STATE_UNKNOWN};
            LineState candidate_{LINE_STATE_UNKNOWN};
            uint8_t candidate_count_{0};

            std::vector<Siedle1nListener *> listeners_{};
            LazyCallbackManager<void()> door_call_callback_{};
            LazyCallbackManager<void()> call_end_callback_{};
    };

    class DoorCallTrigger : public Trigger<>
    {
        public:
            explicit DoorCallTrigger(Siedle1nComponent *parent)
            {
                parent->add_door_call_callback([this]() { this->trigger(); });
            }
    };

    class CallEndTrigger : public Trigger<>
    {
        public:
            explicit CallEndTrigger(Siedle1nComponent *parent)
            {
                parent->add_call_end_callback([this]() { this->trigger(); });
            }
    };
}
