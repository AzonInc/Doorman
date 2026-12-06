#pragma once

#include <string>
#include <vector>

#include "esphome/components/scs_bus/scs_bus.h"
#include "esphome/components/scs_bus/protocol.h"

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/preferences.h"

#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif

namespace esphome::scs_bus
{
    // Fallback if the end of a session is missed on the bus (sessions time out after ~30 s)
    static constexpr uint32_t SESSION_TIMEOUT_MS = 40000;

    #ifdef USE_BINARY_SENSOR
    class SCSBusDeviceListener
    {
        public:
            virtual ~SCSBusDeviceListener() = default;

            template<typename T> void set_type(T type) { this->type_ = type; }
            template<typename T> void set_address(T address) { this->address_ = address; }
            template<typename T> void set_payload(T payload) { this->payload_ = payload; }

            void set_auto_reset(uint32_t auto_reset) { this->auto_reset_ = auto_reset; }

            virtual void turn_on(uint32_t *timer, uint32_t auto_reset) {};
            virtual void turn_off(uint32_t *timer) {};

            uint32_t timer_{0};
            uint32_t auto_reset_{0};

            TemplatableValue<TelegramType> type_{};
            TemplatableValue<uint16_t> address_{};
            TemplatableValue<uint8_t> payload_{};
    };
    #endif

    struct SCSBusDeviceSettings
    {
        uint16_t address{ADDRESS_ANY};
    };

    // A device on the SCS bus, e.g. the indoor station (monitor) of the apartment.
    // Holds the address of the device and uses it to match and send telegrams.
    class SCSBusDeviceComponent : public Component, public SCSBusRemoteListener
    {
#ifdef USE_NUMBER
        SUB_NUMBER(address);
#endif

        public:
            void set_scs_bus(SCSBusComponent *scs_bus) { this->scs_bus_ = scs_bus; }
            void set_internal_id(const std::string &internal_id) { this->internal_id_ = internal_id; }

            // ADDRESS_ANY (65535) = not set
            void set_address(uint16_t address, bool save = true);
            uint16_t get_address() const { return this->address_; }
            bool has_address() const { return this->address_ != ADDRESS_ANY; }
            bool is_in_session() const { return this->in_session_; }

            float get_setup_priority() const override { return setup_priority::DATA; }
            void setup() override;
            void dump_config() override;
            void loop() override;

            void on_telegram(const TelegramData &telegram_data) override;

            // address < 0 = address of the device, payload < 0 = default parameter of the type
            bool send_telegram(TelegramType type, int32_t address = -1, int16_t payload = -1);
            // Opens the door of the outdoor station with the given address.
            // During a session with that outdoor station the indoor stations use
            // open_door_during_call with their own address.
            bool open_door(uint16_t address);

            // Called with the address of the outdoor station when a door opener telegram is received from the bus
            template<typename F> void add_door_opened_callback(F &&callback)
            {
                this->door_opened_callback_.add(std::forward<F>(callback));
            }

            #ifdef USE_BINARY_SENSOR
            void register_listener(SCSBusDeviceListener *listener) { this->listeners_.push_back(listener); }
            #endif

        protected:
            void save_preferences_();

            SCSBusComponent *scs_bus_{nullptr};
            std::string internal_id_;

            ESPPreferenceObject pref_;
            uint16_t address_{ADDRESS_ANY};

            LazyCallbackManager<void(uint16_t)> door_opened_callback_{};

            bool in_session_{false};
            // Outdoor station that called last, the session belongs to it
            uint16_t session_entrance_{ADDRESS_ANY};
            uint32_t session_started_{0};

            #ifdef USE_BINARY_SENSOR
            std::vector<SCSBusDeviceListener *> listeners_{};
            #endif
    };
}
