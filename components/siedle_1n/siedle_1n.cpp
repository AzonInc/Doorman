#include "siedle_1n.h"

#include "esphome/core/log.h"

namespace esphome::siedle_1n
{
    static const char *const TAG = "siedle_1n";

    const char *line_state_to_string(LineState state)
    {
        switch (state)
        {
            case LINE_STATE_IDLE: return "idle";
            case LINE_STATE_DOOR_CALL: return "door_call";
            default: return "unknown";
        }
    }

    void Siedle1nComponent::setup()
    {
        this->pin_->setup();
    }

    void Siedle1nComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "Siedle 1+n:");
        LOG_PIN("  Pin: ", this->pin_);
        ESP_LOGCONFIG(TAG, "  Debounce samples: %u", this->debounce_samples_);
        LOG_UPDATE_INTERVAL(this);
    }

    void Siedle1nComponent::update()
    {
        LineState state = this->pin_->digital_read() ? LINE_STATE_DOOR_CALL : LINE_STATE_IDLE;
        if (state == this->state_)
        {
            this->candidate_count_ = 0;
            return;
        }

        // A new state has to be read several times in a row
        if (state != this->candidate_)
        {
            this->candidate_ = state;
            this->candidate_count_ = 0;
        }

        if (++this->candidate_count_ >= this->debounce_samples_)
        {
            this->candidate_count_ = 0;
            this->set_state_(state);
        }
    }

    void Siedle1nComponent::set_state_(LineState state)
    {
        LineState previous = this->state_;
        this->state_ = state;

        ESP_LOGD(TAG, "Line state: %s -> %s", line_state_to_string(previous), line_state_to_string(state));

        for (auto *listener : this->listeners_)
        {
            listener->on_line_state(state);
        }

        // Not on the first reading after boot
        if (state == LINE_STATE_DOOR_CALL && previous == LINE_STATE_IDLE)
        {
            this->door_call_callback_.call();
        }
    }
}
