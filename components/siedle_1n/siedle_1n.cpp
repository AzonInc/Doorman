#include "siedle_1n.h"

#include "esphome/core/log.h"

#include <cmath>

namespace esphome::siedle_1n
{
    static const char *const TAG = "siedle_1n";

    const char *line_state_to_string(LineState state)
    {
        switch (state)
        {
            case LINE_STATE_NOT_CONNECTED: return "not_connected";
            case LINE_STATE_IDLE: return "idle";
            case LINE_STATE_DOOR_CALL: return "door_call";
            case LINE_STATE_CALL_ACTIVE: return "call_active";
            default: return "unknown";
        }
    }

    void Siedle1nComponent::setup()
    {
        if (this->source_ == nullptr)
        {
            ESP_LOGE(TAG, "No voltage sensor set");
            this->mark_failed();
        }
    }

    void Siedle1nComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "Siedle 1+n:");
        ESP_LOGCONFIG(TAG, "  Call voltage: %.1f V", this->call_voltage_);
        ESP_LOGCONFIG(TAG, "  Busy voltage: %.1f V", this->busy_voltage_);
        ESP_LOGCONFIG(TAG, "  Min voltage: %.1f V", this->min_voltage_);
        ESP_LOGCONFIG(TAG, "  Debounce samples: %u", this->debounce_samples_);
        LOG_UPDATE_INTERVAL(this);
    }

    LineState Siedle1nComponent::classify_(float voltage) const
    {
        if (voltage < this->min_voltage_) return LINE_STATE_NOT_CONNECTED;
        if (voltage >= this->call_voltage_) return LINE_STATE_DOOR_CALL;
        if (voltage <= this->busy_voltage_) return LINE_STATE_CALL_ACTIVE;
        return LINE_STATE_IDLE;
    }

    void Siedle1nComponent::update()
    {
        float sample = this->source_->sample();
        if (std::isnan(sample)) return;

        this->voltage_ = sample * this->voltage_multiplier_ + this->voltage_offset_;

        LineState state = this->classify_(this->voltage_);
        if (state == this->state_)
        {
            this->candidate_count_ = 0;
            return;
        }

        // A new state has to be measured several times in a row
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

        ESP_LOGD(TAG, "Line state: %s -> %s (%.1f V)", line_state_to_string(previous), line_state_to_string(state), this->voltage_);

        for (auto *listener : this->listeners_)
        {
            listener->on_line_state(state);
        }

        if (state == LINE_STATE_DOOR_CALL)
        {
            this->door_call_callback_.call();
        }
        else if (state == LINE_STATE_IDLE && (previous == LINE_STATE_DOOR_CALL || previous == LINE_STATE_CALL_ACTIVE))
        {
            this->call_end_callback_.call();
        }
    }
}
