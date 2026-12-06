#pragma once

#include "esphome/core/automation.h"
#include "scs_bus.h"

namespace esphome::scs_bus
{
    // Actions
    template<typename... Ts>
    class SCSBusSendAction : public Action<Ts...>, public Parented<SCSBusComponent> {
        TEMPLATABLE_VALUE(uint32_t, telegram)
        TEMPLATABLE_VALUE(TelegramType, type)
        TEMPLATABLE_VALUE(uint16_t, address)
        TEMPLATABLE_VALUE(uint8_t, payload)
        TEMPLATABLE_VALUE(uint8_t, repeat)

        public:
            void play(const Ts &...x) override {
                uint8_t repeat = this->repeat_.has_value() ? this->repeat_.value(x...) : 0;

                if (this->telegram_.has_value())
                {
                    this->parent_->send_telegram(this->telegram_.value(x...), repeat);
                }
                else
                {
                    int16_t payload = this->payload_.has_value() ? this->payload_.value(x...) : -1;
                    this->parent_->send_telegram(this->type_.value(x...), this->address_.value(x...), payload, repeat);
                }
            }
    };

    // Callbacks
    #ifdef USE_SCS_BUS_RECEIVED_TELEGRAM_CALLBACK
    class ReceivedTelegramTrigger : public Trigger<TelegramData> {
        public:
            explicit ReceivedTelegramTrigger(SCSBusComponent *parent) {
                parent->add_received_telegram_callback([this](const TelegramData &value) { this->trigger(value); });
            }
    };
    #endif
}
