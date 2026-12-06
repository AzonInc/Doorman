#pragma once

#include "esphome/core/automation.h"
#include "siedle_in_home_bus_device.h"

namespace esphome::siedle_in_home_bus
{
    template<typename... Ts>
    class SiedleInHomeBusDeviceSendAction : public Action<Ts...>, public Parented<SiedleInHomeBusDeviceComponent> {
        TEMPLATABLE_VALUE(TelegramType, type)
        TEMPLATABLE_VALUE(uint8_t, destination)
        TEMPLATABLE_VALUE(uint8_t, destination_bus)

        public:
            void play(const Ts &...x) override {
                int16_t destination_bus = this->destination_bus_.has_value() ? this->destination_bus_.value(x...) : -1;
                this->parent_->send_telegram(this->type_.value(x...), this->destination_.value(x...), destination_bus);
            }
    };

    template<typename... Ts>
    class SiedleInHomeBusDeviceOpenDoorAction : public Action<Ts...>, public Parented<SiedleInHomeBusDeviceComponent> {
        TEMPLATABLE_VALUE(uint8_t, address)

        public:
            void play(const Ts &...x) override { this->parent_->open_door(this->address_.value(x...)); }
    };
}
