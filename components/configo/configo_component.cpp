#include "configo_component.h"

#include <cinttypes>
#include <cstdio>
#include <cstring>

#include "esphome/core/log.h"

namespace esphome::configo
{
    static const char *const TAG = "configo";

    void ConfigoComponent::setup()
    {
        if (this->base_component_->is_failed())
        {
            this->mark_failed(LOG_STR("TC:BUS failed to setup!"));
            return;
        }

        this->setup_transport_();
        this->base_component_->register_remote_listener(this);
    }

    void ConfigoComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "Configo Interface:");
        ESP_LOGCONFIG(TAG, "  Serial Number: %" PRIu32 " (0x%05" PRIX32 ")", this->serial_number_, this->serial_number_);
        ESP_LOGCONFIG(TAG, "  Product Code: %s", this->product_);

        char key[11];
        this->compute_key_(key);
        ESP_LOGCONFIG(TAG, "  Key: %s", key);

        this->dump_transport_(TAG);
    }

    void ConfigoComponent::loop()
    {
        this->poll_transport_();
    }

    void ConfigoComponent::compute_key_(char key[11])
    {
        static const char ALPHABET[] = "ahrensburg";

        // Each of the first 10 digits of (serial * 4194988117) indexes into the alphabet
        char digits[21];
        const int len = snprintf(digits, sizeof(digits), "%llu", static_cast<unsigned long long>(this->serial_number_) * 4194988117ULL);

        for (int i = 0; i < 10; i++)
        {
            key[i] = (i < len) ? ALPHABET[digits[i] - '0'] : '?';
        }
        key[10] = '\0';
    }

    // Bus -> Configo Software
    bool ConfigoComponent::on_receive(const tc_bus::TelegramData &telegram_data, tc_bus::TelegramSource source)
    {
        const bool sent = (source == tc_bus::TelegramSource::LOCAL_SENT);

        this->send_telegram_frame_(sent ? ' ' : (telegram_data.is_response ? '%' : '$'), telegram_data);

        if (sent)
        {
            this->sent_trigger_.trigger();
        }
        else
        {
            this->received_trigger_.trigger();
        }
        return true;
    }

    // Configo Software -> Bus
    void ConfigoComponent::on_frame_(const char *payload, size_t length)
    {
        if (strcmp(payload, "(01") == 0)
        {
            ESP_LOGD(TAG, "Ping received from Configo Software");
            this->send_frame_("#", 1, false);
            return;
        }

        if (strcmp(payload, ".3F") == 0)
        {
            ESP_LOGD(TAG, "Device information requested by Configo Software");

            // Serial Number (5), SW Version (2), Product (2)
            char response[16];
            const int size = snprintf(response, sizeof(response), ".%05" PRIX32 "%s%s", this->serial_number_, DEVICE_SW_VER, this->product_);
            this->send_frame_(response, size, false);
            return;
        }

        tc_bus::TelegramData telegram_data;
        if (parse_telegram_frame_(payload, length, telegram_data))
        {
            ESP_LOGD(TAG, "Telegram received from Configo Software: \"%s\"", payload);
            this->base_component_->send_telegram(telegram_data, this->get_listener_id());
            return;
        }

        ESP_LOGW(TAG, "Unknown message received: \"%s\"", payload);
    }
}
