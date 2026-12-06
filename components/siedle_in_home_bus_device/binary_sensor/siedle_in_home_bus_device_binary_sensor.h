#pragma once

#include "../siedle_in_home_bus_device.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

namespace esphome::siedle_in_home_bus
{
    class DeviceTelegramListenerBinarySensor final : public binary_sensor::BinarySensor, public SiedleInHomeBusDeviceListener
    {
        public:
            void turn_on(uint32_t *timer, uint32_t auto_reset) override
            {
                this->publish_state(true);
                if (auto_reset > 0) *timer = millis() + auto_reset;
            }

            void turn_off(uint32_t *timer) override
            {
                this->publish_state(false);
                *timer = 0;
            }
    };
}
