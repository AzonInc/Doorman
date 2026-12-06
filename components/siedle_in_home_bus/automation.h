#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/log.h"
#include "siedle_in_home_bus.h"

namespace esphome::siedle_in_home_bus
{

    template<typename... Ts>
    class SiedleInHomeBusSendAction : public Action<Ts...>, public Parented<SiedleInHomeBusComponent>
    {
        public:
            TEMPLATABLE_VALUE(uint32_t, raw)
            TEMPLATABLE_VALUE(MessageType, type)
            TEMPLATABLE_VALUE(uint8_t, command)
            TEMPLATABLE_VALUE(uint8_t, destination)
            TEMPLATABLE_VALUE(uint8_t, destination_bus)
            TEMPLATABLE_VALUE(uint8_t, source)
            TEMPLATABLE_VALUE(uint8_t, source_bus)

            void play(const Ts &...x) override
            {
                if (this->raw_.has_value())
                {
                    this->parent_->send_message(SiedleInHomeBusMessage(this->raw_.value(x...)));
                }
                else
                {
                    uint8_t command;
                    if (this->type_.has_value())
                    {
                        MessageType type = this->type_.value(x...);
                        if (type == MESSAGE_TYPE_UNKNOWN)
                        {
                            ESP_LOGW("siedle_in_home_bus", "Cannot send message of type UNKNOWN");
                            return;
                        }
                        command = message_type_to_command(type);
                    }
                    else
                    {
                        command = this->command_.value(x...);
                    }
                    this->parent_->send_message(SiedleInHomeBusMessage(
                        command,
                        this->destination_.value(x...),
                        this->destination_bus_.value(x...),
                        this->source_.value(x...),
                        this->source_bus_.value(x...)));
                }
            }
    };

}  // namespace esphome::siedle_in_home_bus
