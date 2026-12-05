#pragma once

#include "esphome/core/component.h"

#include "esphome/components/tc_bus/protocol.h"
#include "esphome/components/tc_bus/serial_transport.h"
#include "esphome/components/tc_bus/tc_bus.h"

namespace esphome::tc_bus_serial
{
    class TCBusSerialComponent : public Component, public tc_bus::TCBusRemoteListener, public tc_bus::SerialTransport
    {
    public:
        void setup() override;
        void loop() override;
        void dump_config() override;
        bool on_receive(const tc_bus::TelegramData &telegram_data, tc_bus::TelegramSource source) override;

        void set_base_component(tc_bus::TCBusComponent *base_component) { this->base_component_ = base_component; }

    protected:
        void on_frame_(const char *payload, size_t length) override;

        tc_bus::TCBusComponent *base_component_{nullptr};
    };
}
