#pragma once

#include "esphome/components/number/number.h"
#include "../scs_bus.h"

namespace esphome::scs_bus
{
    class EntranceAddressNumber final : public number::Number, public Parented<SCSBusComponent> {
      public:
        EntranceAddressNumber() = default;

      protected:
        void control(float value) override;
    };

    class SecondEntranceAddressNumber final : public number::Number, public Parented<SCSBusComponent> {
      public:
        SecondEntranceAddressNumber() = default;

      protected:
        void control(float value) override;
    };

}
