#include "tc_bus_serial_component.h"

#include "esphome/core/log.h"

namespace esphome::tc_bus_serial
{
    static const char *const TAG = "tc_bus_serial";

    void TCBusSerialComponent::setup()
    {
        if (this->base_component_->is_failed())
        {
            this->mark_failed(LOG_STR("TC:BUS failed to setup!"));
            return;
        }

        this->setup_transport_();
        this->base_component_->register_remote_listener(this);
    }

    void TCBusSerialComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "TC:BUS Serial:");
        this->dump_transport_(TAG);
    }

    void TCBusSerialComponent::loop()
    {
        this->poll_transport_();
    }

    // Bus -> Serial
    bool TCBusSerialComponent::on_receive(const tc_bus::TelegramData &telegram_data, tc_bus::TelegramSource source)
    {
        const bool received = (source != tc_bus::TelegramSource::LOCAL_SENT);
        this->send_telegram_frame_(received ? '$' : ' ', telegram_data);
        return true;
    }

    // Serial -> Bus
    void TCBusSerialComponent::on_frame_(const char *payload, size_t length)
    {
        tc_bus::TelegramData telegram_data;
        if (parse_telegram_frame_(payload, length, telegram_data))
        {
            ESP_LOGD(TAG, "Telegram received from Serial: \"%s\"", payload);
            this->base_component_->send_telegram(telegram_data, this->get_listener_id());
            return;
        }

        ESP_LOGW(TAG, "Unknown message received: \"%s\"", payload);
    }
}
