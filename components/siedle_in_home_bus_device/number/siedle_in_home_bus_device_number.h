#pragma once

#include "esphome/components/number/number.h"
#include "../siedle_in_home_bus_device.h"

namespace esphome::siedle_in_home_bus
{
    class DeviceAddressNumber final : public number::Number, public Parented<SiedleInHomeBusDeviceComponent> {
      public:
        DeviceAddressNumber() = default;

      protected:
        void control(float value) override { this->parent_->set_address(value, true); }
    };
}
