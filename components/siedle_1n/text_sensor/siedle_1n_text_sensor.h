#pragma once

#include "../siedle_1n.h"
#include "esphome/components/text_sensor/text_sensor.h"

namespace esphome::siedle_1n
{
    class LineStateTextSensor final : public text_sensor::TextSensor,
                                      public Component,
                                      public Parented<Siedle1nComponent>,
                                      public Siedle1nListener
    {
        public:
            void setup() override { this->parent_->register_listener(this); }

            void on_line_state(LineState state) override { this->publish_state(line_state_to_string(state)); }
    };
}
