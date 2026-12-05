#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"

#include "esphome/components/tc_bus/protocol.h"
#include "esphome/components/tc_bus/serial_transport.h"
#include "esphome/components/tc_bus/tc_bus.h"

namespace esphome::configo
{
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
        void set_serial_number(uint32_t serial_number) { this->serial_number_ = serial_number; }
        void set_product(const char *product) { this->product_ = product; }

        // Fire when a telegram is received from the bus / sent to the bus
        Trigger<> *get_received_trigger() { return &this->received_trigger_; }
        Trigger<> *get_sent_trigger() { return &this->sent_trigger_; }

    protected:
        void on_frame_(const char *payload, size_t length) override;

        // Derives the key that the Configo Software expects for our serial number
        void compute_key_(char key[11]);

        tc_bus::TCBusComponent *base_component_{nullptr};
        Trigger<> received_trigger_;
        Trigger<> sent_trigger_;
        const char *product_{""};
        uint32_t serial_number_{0};
    };
}
