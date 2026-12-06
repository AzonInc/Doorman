#pragma once

#include "../siedle_1n.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

namespace esphome::siedle_1n
{
    enum SensorType : uint8_t
    {
        SENSOR_TYPE_DOOR_CALL = 0,
        SENSOR_TYPE_CALL_ACTIVE,
        SENSOR_TYPE_CONNECTED,
    };

    class LineStateBinarySensor final : public binary_sensor::BinarySensor,
                                        public Component,
                                        public Parented<Siedle1nComponent>,
                                        public Siedle1nListener
    {
        public:
            void set_type(SensorType type) { this->type_ = type; }
            void set_auto_off(uint32_t auto_off) { this->auto_off_ = auto_off; }

            void setup() override
            {
                this->publish_initial_state(false);
                this->parent_->register_listener(this);
            }

            void on_line_state(LineState state) override
            {
                bool on = false;
                switch (this->type_)
                {
                    case SENSOR_TYPE_DOOR_CALL:
                        on = state == LINE_STATE_DOOR_CALL;
                        break;
                    case SENSOR_TYPE_CALL_ACTIVE:
                        on = state == LINE_STATE_DOOR_CALL || state == LINE_STATE_CALL_ACTIVE;
                        break;
                    case SENSOR_TYPE_CONNECTED:
                        on = state != LINE_STATE_NOT_CONNECTED && state != LINE_STATE_UNKNOWN;
                        break;
                }

                if (on && this->auto_off_ > 0)
                {
                    // Already on (e.g. turned off by the timer while the state is still present)
                    if (this->active_) return;
                    this->active_ = true;
                    this->publish_state(true);
                    this->set_timeout("auto_off", this->auto_off_, [this]() { this->publish_state(false); });
                    return;
                }

                this->active_ = on;
                if (this->auto_off_ > 0)
                {
                    // The timer turns the sensor off
                    return;
                }
                this->publish_state(on);
            }

        protected:
            SensorType type_{SENSOR_TYPE_DOOR_CALL};
            uint32_t auto_off_{0};
            bool active_{false};
    };
}
