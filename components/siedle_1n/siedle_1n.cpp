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
            case LINE_STATE_IDLE: return "idle";
            case LINE_STATE_DOOR_CALL: return "door_call";
            default: return "unknown";
        }
    }

    void Siedle1nComponent::setup()
    {
        if (this->pin_ != nullptr)
        {
            this->pin_->setup();
        }
    }

    void Siedle1nComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "Siedle 1+n:");
        if (this->pin_ != nullptr)
        {
            LOG_PIN("  Pin: ", this->pin_);
        }
#ifdef USE_SIEDLE_1N_ADC
        if (this->adc_ != nullptr)
        {
            ESP_LOGCONFIG(TAG, "  Input: ADC (line voltage = sample * %.3f + %.3f)", this->voltage_multiplier_, this->voltage_offset_);
            ESP_LOGCONFIG(TAG, "  Idle below: %.1f V", this->idle_voltage_);
            ESP_LOGCONFIG(TAG, "  Door call above: %.1f V", this->call_voltage_);
        }
#endif
        ESP_LOGCONFIG(TAG, "  Debounce samples: %u", this->debounce_samples_);
        LOG_UPDATE_INTERVAL(this);
    }

    LineState Siedle1nComponent::read_state_()
    {
#ifdef USE_SIEDLE_1N_ADC
        if (this->adc_ != nullptr)
        {
            float sample = this->adc_->sample();
            if (std::isnan(sample))
            {
                return LINE_STATE_UNKNOWN;
            }

            float voltage = sample * this->voltage_multiplier_ + this->voltage_offset_;
            this->line_voltage_ = voltage;

            if (voltage >= this->call_voltage_)
            {
                return LINE_STATE_DOOR_CALL;
            }
            if (voltage <= this->idle_voltage_)
            {
                return LINE_STATE_IDLE;
            }

            // Between the thresholds: keep the current state (hysteresis)
            return this->state_;
        }
#endif
        if (this->pin_ != nullptr)
        {
            return this->pin_->digital_read() ? LINE_STATE_DOOR_CALL : LINE_STATE_IDLE;
        }
        return LINE_STATE_UNKNOWN;
    }

    void Siedle1nComponent::update()
    {
        LineState state = this->read_state_();
        if (state == LINE_STATE_UNKNOWN || state == this->state_)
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

        if (std::isnan(this->line_voltage_))
        {
            ESP_LOGD(TAG, "Line state: %s -> %s", line_state_to_string(previous), line_state_to_string(state));
        }
        else
        {
            ESP_LOGD(TAG, "Line state: %s -> %s (%.1f V)", line_state_to_string(previous), line_state_to_string(state), this->line_voltage_);
        }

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
