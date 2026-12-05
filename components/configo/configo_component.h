#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"

#include "esphome/components/tc_bus/protocol.h"
#include "esphome/components/tc_bus/serial_transport.h"
#include "esphome/components/tc_bus/tc_bus.h"

namespace esphome::configo
{
    // Fixed device identity reported to the Configo Software.
    //
    // The Configo Software derives its unlock key from the serial number, so the
    // serial number and its key belong together and are fixed here. Enter DEVICE_KEY
    // in the Configo Software for this device; it is also logged on boot.
    //   Serial number: 0xCAFFE (831486)
    //   Key:           enrrauerrg
    static constexpr uint32_t DEVICE_SERIAL = 0xCAFFE;
    static constexpr const char *DEVICE_KEY = "enrrauerrg";

    // SW Version 1.0
    static constexpr const char *DEVICE_SW_VER = "10";

    class ConfigoComponent : public Component, public tc_bus::TCBusRemoteListener, public tc_bus::SerialTransport
    {
    public:
        void setup() override;
        void loop() override;
        void dump_config() override;
        bool on_receive(const tc_bus::TelegramData &telegram_data, tc_bus::TelegramSource source) override;

        void set_base_component(tc_bus::TCBusComponent *base_component) { this->base_component_ = base_component; }
        void set_product(const char *product) { this->product_ = product; }

        // Fire when a telegram is received from the bus / sent to the bus
        Trigger<> *get_received_trigger() { return &this->received_trigger_; }
        Trigger<> *get_sent_trigger() { return &this->sent_trigger_; }

    protected:
        void on_frame_(const char *payload, size_t length) override;

        tc_bus::TCBusComponent *base_component_{nullptr};
        Trigger<> received_trigger_;
        Trigger<> sent_trigger_;
        const char *product_{""};
    };
}
