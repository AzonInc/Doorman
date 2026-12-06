#pragma once

#include <string>
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

#define LOG_SIEDLE_MESSAGE(prefix, msg) \
    if ((msg) != nullptr) { \
        ESP_LOGCONFIG(TAG, "%sMessage:", prefix); \
        ESP_LOGCONFIG(TAG, "%s  Command:     0x%02X", prefix, (msg)->get_command()); \
        ESP_LOGCONFIG(TAG, "%s  Destination: 0x%X:0x%02X", prefix, (msg)->get_destination_bus(), (msg)->get_destination()); \
        ESP_LOGCONFIG(TAG, "%s  Source:      0x%X:0x%02X", prefix, (msg)->get_source_bus(), (msg)->get_source()); \
    }

namespace esphome::siedle_in_home_bus
{

    // Named commands. Collected by the community from several installations and decoded
    // with the bit layout below. Types marked with (?) were only seen during programming
    // and their meaning is an assumption.
    enum MessageType {
        MESSAGE_TYPE_UNKNOWN,
        MESSAGE_TYPE_DOOR_CALL,               // 0x31  door station -> indoor station
        MESSAGE_TYPE_OPEN_DOOR,               // 0x0C  indoor station -> door station
        MESSAGE_TYPE_LIGHT,                   // 0x2C  indoor station -> 0x00
        MESSAGE_TYPE_START_TALKING,           // 0x01  audio on
        MESSAGE_TYPE_STOP_TALKING,            // 0x21  audio off
        MESSAGE_TYPE_CALLBACK,                // 0x39  indoor station calls the door station back
        MESSAGE_TYPE_ON_BUS,                  // 0x28  device announces itself (?)
        MESSAGE_TYPE_ONLINE,                  // 0x0E  device is online (?)
        MESSAGE_TYPE_SEGMENT,                 // 0x10  bus controller segment message (?)
        MESSAGE_TYPE_ADDRESS_REQUEST,         // 0x33  address check (?)
        MESSAGE_TYPE_ADDRESS_CONFIRM,         // 0x24  address confirmed by the bus controller (?)
        MESSAGE_TYPE_DELETE_ADDRESSES,        // 0x1C  bus controller deletes addresses (?)
        MESSAGE_TYPE_PROGRAMMING_MODE_START,  // 0x30  bus controller starts programming mode
        MESSAGE_TYPE_PROGRAMMING_MODE_STOP,   // 0x08  bus controller stops programming mode
        MESSAGE_TYPE_PROGRAMMING_MODE_DEVICE, // 0x3A  device enters programming mode (?)
    };

    static constexpr uint8_t DEFAULT_BUS = 0x08;
    // Address that matches every message (binary sensors) and marks "not set" (255)
    static constexpr uint8_t ADDRESS_ANY = 0xFF;

    const char* message_type_to_string(MessageType type);
    MessageType string_to_message_type(const char* str);
    // Returns 0xFF for MESSAGE_TYPE_UNKNOWN
    uint8_t message_type_to_command(MessageType type);
    MessageType command_to_message_type(uint8_t command);

    class SiedleInHomeBusMessage
    {
        public:
            SiedleInHomeBusMessage(uint8_t command, uint8_t destination, uint8_t destination_bus,
                                   uint8_t source, uint8_t source_bus);
            explicit SiedleInHomeBusMessage(uint32_t raw) : raw_(raw) {}

            uint32_t get_raw() const { return this->raw_; }
            std::string to_string() const;
            bool has_unexpected_bits() const;

            MessageType get_type() const        { return command_to_message_type(this->get_command()); }
            uint8_t get_command() const         { return (this->raw_ >> 23) & 0x3F; }
            uint8_t get_destination() const     { return (this->raw_ >> 18) & 0x1F; }
            uint8_t get_destination_bus() const { return (this->raw_ >> 14) & 0x0F; }
            uint8_t get_source() const          { return (this->raw_ >>  6) & 0x1F; }
            uint8_t get_source_bus() const      { return (this->raw_ >>  2) & 0x0F; }

        protected:
            uint32_t raw_{0};

            uint8_t get_prolog() const { return (this->raw_ >> 29) & 0x07; }
            uint8_t get_middle() const { return (this->raw_ >> 11) & 0x07; }
            uint8_t get_epilog() const { return  this->raw_        & 0x03; }

            static constexpr uint8_t PROLOG = 0b010;
            static constexpr uint8_t MIDDLE = 0b010;
            static constexpr uint8_t EPILOG = 0b00;
    };

    // Builder / parser
    SiedleInHomeBusMessage buildMessage(MessageType type, uint8_t destination, uint8_t source,
                                        uint8_t destination_bus = DEFAULT_BUS, uint8_t source_bus = DEFAULT_BUS);
    SiedleInHomeBusMessage parseMessage(uint32_t raw);

}  // namespace esphome::siedle_in_home_bus
