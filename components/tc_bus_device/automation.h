#pragma once

#include "util.h"
#include "tc_bus_device.h"

#include "esphome/components/tc_bus/tc_bus.h"
#include "esphome/components/tc_bus/protocol.h"

#include "esphome/core/automation.h"
#include "esphome/core/component.h"

namespace esphome::tc_bus
{
    // Actions
    template<typename... Ts>
    class TCBusDeviceSendAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        TEMPLATABLE_VALUE(TelegramType, type)
        TEMPLATABLE_VALUE(uint8_t, address)
        TEMPLATABLE_VALUE(uint32_t, payload)

        public:
            void play(const Ts &...x) override {
                this->parent_->send_telegram(this->type_.value(x...), this->address_.value(x...), this->payload_.value(x...));
            }
    };

    template<typename... Ts>
    class TCBusDeviceUpdateSettingAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        TEMPLATABLE_VALUE(SettingType, type)
        TEMPLATABLE_VALUE(uint16_t, value)

        public:
            void play(const Ts &...x) override {
                this->parent_->update_setting(this->type_.value(x...), this->value_.value(x...));
            }
    };

    template<typename... Ts>
    class TCBusDeviceUpdateDoorbellButtonAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        TEMPLATABLE_VALUE(uint8_t, button_row)
        TEMPLATABLE_VALUE(uint8_t, button_col)
        TEMPLATABLE_VALUE(DoorbellButtonAction, primary_action)
        TEMPLATABLE_VALUE(uint32_t, primary_payload)
        TEMPLATABLE_VALUE(DoorbellButtonAction, secondary_action)
        TEMPLATABLE_VALUE(uint32_t, secondary_payload)

        public:
            void play(const Ts &...x) override {
                DoorbellButtonConfig button;

                if (this->primary_action_.has_value())
                {
                    button.primary_action = this->primary_action_.value(x...);
                }

                if (this->primary_payload_.has_value())
                {
                    button.primary_payload = this->primary_payload_.value(x...);
                }

                if (this->secondary_action_.has_value())
                {
                    button.secondary_action = this->secondary_action_.value(x...);
                }

                if (this->secondary_payload_.has_value())
                {
                    button.secondary_payload = this->secondary_payload_.value(x...);
                }

                this->parent_->update_doorbell_button(this->button_row_.value(x...), this->button_col_.value(x...), button);
            }
    };

    template<typename... Ts>
    class TCBusDeviceReadMemoryAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        public:
            void play(const Ts &...x) override {
                this->parent_->read_memory();
            }
    };

    template<typename... Ts>
    class TCBusDeviceReadSettingAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        TEMPLATABLE_VALUE(SettingType, type)

        public:
            void play(const Ts &...x) override {
                this->parent_->read_setting(this->type_.value(x...));
            }
    };

    template<typename... Ts>
    class TCBusDeviceIdentifyAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        public:
            void play(const Ts &...x) override {
                this->parent_->identify_device();
            }
    };

    template<typename... Ts>
    class TCBusDeviceOpenDoorAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        public:
            void play(const Ts &...x) override {
                this->parent_->open_door();
            }
    };

    template<typename... Ts>
    class TCBusDeviceCallAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        TEMPLATABLE_VALUE(uint32_t, address)
        TEMPLATABLE_VALUE(bool, internal)

        public:
            void play(const Ts &...x) override {
                this->parent_->call(this->address_.value(x...), this->internal_.value(x...));
            }
    };

    template<typename... Ts>
    class TCBusDeviceAnswerCallAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        public:
            void play(const Ts &...x) override {
                this->parent_->answer_call();
            }
    };

    template<typename... Ts>
    class TCBusDeviceEndCallAction : public Action<Ts...>, public Parented<TCBusDeviceComponent>
    {
        public:
            void play(const Ts &...x) override {
                this->parent_->end_call();
            }
    };

    // Callbacks
    #ifdef USE_READ_MEMORY_COMPLETE_CALLBACK
    class ReadMemoryCompleteTrigger : public Trigger<> {
        public:
            explicit ReadMemoryCompleteTrigger(TCBusDeviceComponent *parent) {
                parent->add_read_memory_complete_callback([this]() { this->trigger(); });
            }
    };
    #endif

    #ifdef USE_READ_MEMORY_FAILED_CALLBACK
    class ReadMemoryTimeoutTrigger : public Trigger<> {
        public:
            explicit ReadMemoryTimeoutTrigger(TCBusDeviceComponent *parent) {
                parent->add_read_memory_failed_callback([this]() { this->trigger(); });
            }
    };
    #endif

    #ifdef USE_IDENTIFY_FAILED_CALLBACK
    class IdentifyTimeoutTrigger : public Trigger<> {
        public:
            explicit IdentifyTimeoutTrigger(TCBusDeviceComponent *parent) {
                parent->add_identify_failed_callback([this]() { this->trigger(); });
            }
    };
    #endif
    
    #ifdef USE_IDENTIFY_UNKNOWN_CALLBACK
    class IdentifyUnknownTrigger : public Trigger<> {
        public:
            explicit IdentifyUnknownTrigger(TCBusDeviceComponent *parent) {
                parent->add_identify_failed_callback([this]() { this->trigger(); });
            }
    };
    #endif

    #ifdef USE_IDENTIFY_CALLBACK
    class IdentifyCompleteTrigger : public Trigger<> {
        public:
            explicit IdentifyCompleteTrigger(TCBusDeviceComponent *parent) {
                parent->add_identify_callback([this]() { this->trigger(); });
            }
    };
    #endif

    #ifdef USE_IDENTIFY_COMPLETE_CALLBACK
    class IdentifyCompleteTrigger : public Trigger<ModelData> {
        public:
            explicit IdentifyCompleteTrigger(TCBusDeviceComponent *parent) {
                parent->add_identify_complete_callback([this](const ModelData &value) { this->trigger(value); });
            }
    };
    #endif

    #ifdef USE_INCOMING_CALL_CALLBACK
    class IncomingCallTrigger : public Trigger<TelegramData> {
        public:
            explicit IncomingCallTrigger(TCBusDeviceComponent *parent) {
                parent->add_incoming_call_callback([this](const TelegramData &value) { this->trigger(value); });
            }
    };
    #endif

    #ifdef USE_CALL_STARTED_CALLBACK
    class CallStartedTrigger : public Trigger<TelegramData> {
        public:
            explicit CallStartedTrigger(TCBusDeviceComponent *parent) {
                parent->add_call_started_callback([this](const TelegramData &value) { this->trigger(value); });
            }
    };
    #endif

    #ifdef USE_CALL_ENDED_CALLBACK
    class CallEndedTrigger : public Trigger<TelegramData> {
        public:
            explicit CallEndedTrigger(TCBusDeviceComponent *parent) {
                parent->add_call_ended_callback([this](const TelegramData &value) { this->trigger(value); });
            }
    };
    #endif

    #ifdef USE_CALL_FAILED_CALLBACK
    class CallFailedTrigger : public Trigger<> {
        public:
            explicit CallFailedTrigger(TCBusDeviceComponent *parent) {
                parent->add_call_failed_callback([this]() { this->trigger(); });
            }
    };
    #endif
}