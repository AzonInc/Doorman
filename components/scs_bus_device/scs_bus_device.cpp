#include "scs_bus_device.h"

#include "esphome/core/log.h"

namespace esphome::scs_bus
{
    static const char *const TAG = "scs_bus_device";

    void SCSBusDeviceComponent::setup()
    {
        ESP_LOGCONFIG(TAG, "Running setup");

        if (this->scs_bus_->is_failed())
        {
            this->mark_failed(LOG_STR("SCS bus failed to setup!"));
            return;
        }

        uint32_t hash = fnv1_hash("scs_bus_device_" + this->internal_id_);
        this->pref_ = global_preferences->make_preference<SCSBusDeviceSettings>(hash, true);

        SCSBusDeviceSettings recovered{};
        if (this->pref_.load(&recovered))
        {
            this->address_ = recovered.address;
        }

        #ifdef USE_NUMBER
        if (this->address_number_ != nullptr)
        {
            this->address_number_->publish_state(this->address_);
        }
        #endif

        this->scs_bus_->register_remote_listener(this);
    }

    void SCSBusDeviceComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "SCS Bus Device:");
        if (this->has_address())
        {
            ESP_LOGCONFIG(TAG, "  Address: 0x%04X (%u)", this->address_, this->address_);
        }
        else
        {
            ESP_LOGCONFIG(TAG, "  Address: not set");
        }
    }

    void SCSBusDeviceComponent::set_address(uint16_t address, bool save)
    {
        this->address_ = address;

        #ifdef USE_NUMBER
        if (this->address_number_ != nullptr)
        {
            this->address_number_->publish_state(address);
        }
        #endif

        if (save) this->save_preferences_();
    }

    void SCSBusDeviceComponent::save_preferences_()
    {
        SCSBusDeviceSettings settings{};
        settings.address = this->address_;

        if (!this->pref_.save(&settings))
        {
            ESP_LOGW(TAG, "Failed to save settings to flash memory.");
        }
    }

    void SCSBusDeviceComponent::loop()
    {
        const uint32_t now = millis();

        if (this->in_session_ && now - this->session_started_ > SESSION_TIMEOUT_MS)
        {
            this->in_session_ = false;
        }

        #ifdef USE_BINARY_SENSOR
        // Turn off binary sensors after auto_off
        for (auto *listener : this->listeners_)
        {
            if (listener->timer_ && static_cast<int32_t>(now - listener->timer_) > 0)
            {
                listener->turn_off(&listener->timer_);
            }
        }
        #endif
    }

    void SCSBusDeviceComponent::on_telegram(const TelegramData &telegram_data)
    {
        if (telegram_data.type == TELEGRAM_TYPE_UNKNOWN || telegram_data.is_extended) return;

        const bool own = this->has_address() && telegram_data.address == this->address_;

        // Session tracking: the door call carries the address of the outdoor station,
        // session_start the address of the indoor station that answers.
        // stop_talking is sent by the indoor station (handset down) or the outdoor station (timeout).
        if (telegram_data.type == TELEGRAM_TYPE_DOOR_CALL)
        {
            this->session_entrance_ = telegram_data.address;
        }
        else if (telegram_data.type == TELEGRAM_TYPE_SESSION_START)
        {
            if (own)
            {
                this->in_session_ = true;
                this->session_started_ = millis();
            }
            else if (!this->has_address())
            {
                ESP_LOGI(TAG, "Session started by indoor station 0x%04X (%u). Set this as the address if it is your indoor station.",
                         telegram_data.address, telegram_data.address);
            }
        }
        else if (telegram_data.type == TELEGRAM_TYPE_STOP_TALKING &&
                 (own || telegram_data.address == this->session_entrance_))
        {
            this->in_session_ = false;
        }

        // Door opener sent by an indoor station: to the outdoor station when idle,
        // with the own address during a call
        if (telegram_data.type == TELEGRAM_TYPE_OPEN_DOOR)
        {
            this->door_opened_callback_.call(telegram_data.address);
        }
        else if (telegram_data.type == TELEGRAM_TYPE_OPEN_DOOR_DURING_CALL && own && this->session_entrance_ != ADDRESS_ANY)
        {
            this->door_opened_callback_.call(this->session_entrance_);
        }

        #ifdef USE_BINARY_SENSOR
        for (auto *listener : this->listeners_)
        {
            if (!listener->type_.has_value() || listener->type_.value() != telegram_data.type) continue;

            // Not set = address of the device, ADDRESS_ANY / 0xFF = any
            uint16_t address = listener->address_.has_value() ? listener->address_.value() : this->address_;
            uint8_t payload = listener->payload_.value_or(0xFF);

            if ((address == ADDRESS_ANY || telegram_data.address == address) &&
                (payload == 0xFF || telegram_data.payload == payload))
            {
                listener->turn_on(&listener->timer_, listener->auto_reset_);
            }
        }
        #endif
    }

    bool SCSBusDeviceComponent::send_telegram(TelegramType type, int32_t address, int16_t payload)
    {
        if (address < 0)
        {
            if (!this->has_address())
            {
                ESP_LOGW(TAG, "Cannot send %s, the address of the device is not set", telegram_type_to_string(type));
                return false;
            }
            address = this->address_;
        }

        this->scs_bus_->send_telegram(type, static_cast<uint16_t>(address), payload);
        return true;
    }

    bool SCSBusDeviceComponent::open_door(uint16_t address)
    {
        if (address == ADDRESS_ANY)
        {
            ESP_LOGW(TAG, "Cannot open the door, the address of the outdoor station is not set");
            return false;
        }

        if (this->in_session_ && this->has_address() && address == this->session_entrance_)
        {
            return this->send_telegram(TELEGRAM_TYPE_OPEN_DOOR_DURING_CALL);
        }

        return this->send_telegram(TELEGRAM_TYPE_OPEN_DOOR, address);
    }
}
