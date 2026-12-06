#pragma once

#include <string>
#include <vector>

#include "esphome/components/siedle_in_home_bus/siedle_in_home_bus.h"
#include "esphome/components/siedle_in_home_bus/protocol.h"

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/preferences.h"

#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif

namespace esphome::siedle_in_home_bus
{
    #ifdef USE_BINARY_SENSOR
    class SiedleInHomeBusDeviceListener
    {
        public:
            virtual ~SiedleInHomeBusDeviceListener() = default;

            template<typename T> void set_type(T type) { this->type_ = type; }
            template<typename T> void set_address(T address) { this->address_ = address; }

            void set_auto_reset(uint32_t auto_reset) { this->auto_reset_ = auto_reset; }

            virtual void turn_on(uint32_t *timer, uint32_t auto_reset) {};
            virtual void turn_off(uint32_t *timer) {};

            uint32_t timer_{0};
            uint32_t auto_reset_{0};

            TemplatableValue<TelegramType> type_{};
            // Address of the other device of the telegram, e.g. the door station
            TemplatableValue<uint8_t> address_{};
    };
    #endif

    struct SiedleInHomeBusDeviceSettings
    {
        uint8_t address{ADDRESS_ANY};
    };

    // A device on the In-Home bus, e.g. the indoor station of the apartment.
    // Holds the address of the device and uses it to match and send telegrams.
    class SiedleInHomeBusDeviceComponent : public Component, public SiedleInHomeBusListener
    {
#ifdef USE_NUMBER
        SUB_NUMBER(address);
#endif

        public:
            void set_siedle_in_home_bus(SiedleInHomeBusComponent *bus) { this->siedle_in_home_bus_ = bus; }
            void set_internal_id(const std::string &internal_id) { this->internal_id_ = internal_id; }
            void set_bus(uint8_t bus) { this->bus_ = bus; }

            // ADDRESS_ANY (255) = not set
            void set_address(uint8_t address, bool save = true);
            uint8_t get_address() const { return this->address_; }
            bool has_address() const { return this->address_ != ADDRESS_ANY; }

            float get_setup_priority() const override { return setup_priority::DATA; }
            void setup() override;
            void dump_config() override;
            void loop() override;

            void on_telegram(const SiedleInHomeBusTelegram &msg) override;

            // The source is the address of the device. destination_bus < 0 = bus of the device
            bool send_telegram(TelegramType type, uint8_t destination, int16_t destination_bus = -1);
            // Opens the door of the door station with the given address
            bool open_door(uint8_t address);

            // Called with the address of the door station when a door opener telegram is received from the bus
            template<typename F> void add_door_opened_callback(F &&callback)
            {
                this->door_opened_callback_.add(std::forward<F>(callback));
            }

            #ifdef USE_BINARY_SENSOR
            void register_listener(SiedleInHomeBusDeviceListener *listener) { this->listeners_.push_back(listener); }
            #endif

        protected:
            void save_preferences_();

            SiedleInHomeBusComponent *siedle_in_home_bus_{nullptr};
            std::string internal_id_;
            uint8_t bus_{DEFAULT_BUS};

            LazyCallbackManager<void(uint8_t)> door_opened_callback_{};

            ESPPreferenceObject pref_;
            uint8_t address_{ADDRESS_ANY};

            #ifdef USE_BINARY_SENSOR
            std::vector<SiedleInHomeBusDeviceListener *> listeners_{};
            #endif
    };
}
