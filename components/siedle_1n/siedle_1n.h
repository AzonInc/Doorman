#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"

#include <vector>

namespace esphome::siedle_1n
{
    // State of the call line (terminal 7 against terminal 1).
    // Siedle 1+n is not a bus and carries no data. The door station signals a door call
    // with the line voltage: around 15 V DC idle, around 24 V DC while the bell button is pressed.
    // The detection circuit turns that into a digital signal.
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
            void set_debounce_samples(uint8_t samples) { this->debounce_samples_ = samples; }

            LineState get_line_state() const { return this->state_; }

            void register_listener(Siedle1nListener *listener) { this->listeners_.push_back(listener); }

            template<typename F> void add_door_call_callback(F &&callback)
            {
                this->door_call_callback_.add(std::forward<F>(callback));
            }

        protected:
            void set_state_(LineState state);

            GPIOPin *pin_{nullptr};
            uint8_t debounce_samples_{3};

            LineState state_{LINE_STATE_UNKNOWN};
            LineState candidate_{LINE_STATE_UNKNOWN};
            uint8_t candidate_count_{0};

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
