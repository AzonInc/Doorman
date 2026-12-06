#pragma once

#include "esphome/components/number/number.h"
#include "../scs_bus_device.h"

namespace esphome::scs_bus
{
    class DeviceAddressNumber final : public number::Number, public Parented<SCSBusDeviceComponent> {
      public:
        DeviceAddressNumber() = default;

      protected:
        void control(float value) override { this->parent_->set_address(value, true); }
    };
}
