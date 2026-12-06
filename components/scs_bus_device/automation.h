#pragma once

#include "esphome/core/automation.h"
#include "scs_bus_device.h"

namespace esphome::scs_bus
{
    template<typename... Ts>
    class SCSBusDeviceSendAction : public Action<Ts...>, public Parented<SCSBusDeviceComponent> {
        TEMPLATABLE_VALUE(TelegramType, type)
        TEMPLATABLE_VALUE(uint16_t, address)
        TEMPLATABLE_VALUE(uint8_t, payload)

        public:
            void play(const Ts &...x) override {
                int32_t address = this->address_.has_value() ? this->address_.value(x...) : -1;
                int16_t payload = this->payload_.has_value() ? this->payload_.value(x...) : -1;
                this->parent_->send_telegram(this->type_.value(x...), address, payload);
            }
    };

    template<typename... Ts>
    class SCSBusDeviceOpenDoorAction : public Action<Ts...>, public Parented<SCSBusDeviceComponent> {
        TEMPLATABLE_VALUE(uint16_t, address)

        public:
            void play(const Ts &...x) override { this->parent_->open_door(this->address_.value(x...)); }
    };
}
