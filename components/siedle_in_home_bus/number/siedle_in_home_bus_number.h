#pragma once

#include "esphome/components/number/number.h"
#include "../siedle_in_home_bus.h"

namespace esphome::siedle_in_home_bus
{
    class EntranceAddressNumber final : public number::Number, public Parented<SiedleInHomeBusComponent> {
      public:
        EntranceAddressNumber() = default;

      protected:
        void control(float value) override;
    };

    class SecondEntranceAddressNumber final : public number::Number, public Parented<SiedleInHomeBusComponent> {
      public:
        SecondEntranceAddressNumber() = default;

      protected:
        void control(float value) override;
    };

}
