#pragma once

#include "../scs_bus.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

namespace esphome::scs_bus
{
    class BusTelegramListenerBinarySensor final : public binary_sensor::BinarySensor, public SCSBusBinarySensorListener
    {
        public:
            void turn_on(uint32_t *timer, uint32_t auto_reset) override;
            void turn_off(uint32_t *timer) override;
    };
}
