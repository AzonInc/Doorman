#include "siedle_in_home_bus_device.h"

#include "esphome/core/log.h"

namespace esphome::siedle_in_home_bus
{
    static const char *const TAG = "siedle_in_home_bus_device";

    void SiedleInHomeBusDeviceComponent::setup()
    {
        ESP_LOGCONFIG(TAG, "Running setup");

        if (this->siedle_in_home_bus_->is_failed())
        {
            this->mark_failed(LOG_STR("In-Home bus failed to setup!"));
            return;
        }

        uint32_t hash = fnv1_hash("siedle_in_home_bus_device_" + this->internal_id_);
        this->pref_ = global_preferences->make_preference<SiedleInHomeBusDeviceSettings>(hash, true);

        SiedleInHomeBusDeviceSettings recovered{};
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

        this->siedle_in_home_bus_->register_listener(this);
    }

    void SiedleInHomeBusDeviceComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "Siedle In-Home Bus Device:");
        ESP_LOGCONFIG(TAG, "  Bus: 0x%X", this->bus_);
        if (this->has_address())
        {
            ESP_LOGCONFIG(TAG, "  Address: 0x%02X (%u)", this->address_, this->address_);
        }
        else
        {
            ESP_LOGCONFIG(TAG, "  Address: not set");
        }
    }

    void SiedleInHomeBusDeviceComponent::set_address(uint8_t address, bool save)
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

    void SiedleInHomeBusDeviceComponent::save_preferences_()
    {
        SiedleInHomeBusDeviceSettings settings{};
        settings.address = this->address_;

        if (!this->pref_.save(&settings))
        {
            ESP_LOGW(TAG, "Failed to save settings to flash memory.");
        }
    }

    void SiedleInHomeBusDeviceComponent::loop()
    {
        #ifdef USE_BINARY_SENSOR
        // Turn off binary sensors after auto_off
        const uint32_t now = millis();
        for (auto *listener : this->listeners_)
        {
            if (listener->timer_ && static_cast<int32_t>(now - listener->timer_) > 0)
            {
                listener->turn_off(&listener->timer_);
            }
        }
        #endif
    }

    void SiedleInHomeBusDeviceComponent::on_message(const SiedleInHomeBusMessage &msg)
    {
        const MessageType type = msg.get_type();
        if (type == MESSAGE_TYPE_UNKNOWN) return;

        const uint8_t destination = msg.get_destination();
        const uint8_t source = msg.get_source();

        if (type == MESSAGE_TYPE_DOOR_CALL && !this->has_address())
        {
            ESP_LOGI(TAG, "Door call for indoor station 0x%02X (%u). Set this as the address if it is your indoor station.",
                     destination, destination);
        }

        // Door opener sent by the indoor station to the entrance
        const uint8_t entrance_address = this->siedle_in_home_bus_->get_entrance_address();
        if (type == MESSAGE_TYPE_OPEN_DOOR && entrance_address != ADDRESS_ANY && destination == entrance_address &&
            (!this->has_address() || source == this->address_))
        {
            this->door_opened_callback_.call();
        }

        #ifdef USE_BINARY_SENSOR
        for (auto *listener : this->listeners_)
        {
            if (!listener->type_.has_value() || listener->type_.value() != type) continue;

            // Address of the other device, not set or ADDRESS_ANY = any
            const uint8_t other = listener->address_.value_or(ADDRESS_ANY);
            bool match;

            if (!this->has_address())
            {
                // No device address yet: messages of all devices match
                match = other == ADDRESS_ANY || destination == other || source == other;
            }
            else if (destination == this->address_)
            {
                match = other == ADDRESS_ANY || source == other;
            }
            else if (source == this->address_)
            {
                match = other == ADDRESS_ANY || destination == other;
            }
            else
            {
                match = false;
            }

            if (match)
            {
                listener->turn_on(&listener->timer_, listener->auto_reset_);
            }
        }
        #endif
    }

    bool SiedleInHomeBusDeviceComponent::send_message(MessageType type, uint8_t destination, int16_t destination_bus)
    {
        if (type == MESSAGE_TYPE_UNKNOWN)
        {
            ESP_LOGW(TAG, "Cannot send message of type UNKNOWN");
            return false;
        }

        if (!this->has_address())
        {
            ESP_LOGW(TAG, "Cannot send %s, the address of the device is not set", message_type_to_string(type));
            return false;
        }

        const uint8_t dst_bus = destination_bus < 0 ? this->bus_ : static_cast<uint8_t>(destination_bus);
        this->siedle_in_home_bus_->send_message(buildMessage(type, destination, this->address_, dst_bus, this->bus_));
        return true;
    }

    bool SiedleInHomeBusDeviceComponent::open_door()
    {
        const uint8_t entrance_address = this->siedle_in_home_bus_->get_entrance_address();
        if (entrance_address == ADDRESS_ANY)
        {
            ESP_LOGW(TAG, "Cannot open the door, the entrance address is not set");
            return false;
        }

        return this->send_message(MESSAGE_TYPE_OPEN_DOOR, entrance_address);
    }
}
