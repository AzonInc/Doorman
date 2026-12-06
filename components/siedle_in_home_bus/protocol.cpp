#include "protocol.h"
#include <cctype>
#include <cstdio>

namespace esphome::siedle_in_home_bus
{

    static const char *const TAG = "siedle_in_home_bus.protocol";

    struct TelegramEntry {
        TelegramType type;
        const char *name;
        uint8_t command;
    };

    static const TelegramEntry telegram_type_table[] = {
        {TELEGRAM_TYPE_UNKNOWN,                 "UNKNOWN",                 0xFF},
        {TELEGRAM_TYPE_DOOR_CALL,               "DOOR_CALL",               0x31},
        {TELEGRAM_TYPE_OPEN_DOOR,               "OPEN_DOOR",               0x0C},
        {TELEGRAM_TYPE_LIGHT,                   "LIGHT",                   0x2C},
        {TELEGRAM_TYPE_START_TALKING,           "START_TALKING",           0x01},
        {TELEGRAM_TYPE_STOP_TALKING,            "STOP_TALKING",            0x21},
        {TELEGRAM_TYPE_CALLBACK,                "CALLBACK",                0x39},
        {TELEGRAM_TYPE_ON_BUS,                  "ON_BUS",                  0x28},
        {TELEGRAM_TYPE_ONLINE,                  "ONLINE",                  0x0E},
        {TELEGRAM_TYPE_SEGMENT,                 "SEGMENT",                 0x10},
        {TELEGRAM_TYPE_ADDRESS_REQUEST,         "ADDRESS_REQUEST",         0x33},
        {TELEGRAM_TYPE_ADDRESS_CONFIRM,         "ADDRESS_CONFIRM",         0x24},
        {TELEGRAM_TYPE_DELETE_ADDRESSES,        "DELETE_ADDRESSES",        0x1C},
        {TELEGRAM_TYPE_PROGRAMMING_MODE_START,  "PROGRAMMING_MODE_START",  0x30},
        {TELEGRAM_TYPE_PROGRAMMING_MODE_STOP,   "PROGRAMMING_MODE_STOP",   0x08},
        {TELEGRAM_TYPE_PROGRAMMING_MODE_DEVICE, "PROGRAMMING_MODE_DEVICE", 0x3A},
    };

    const char* telegram_type_to_string(TelegramType type)
    {
        for (const auto &entry : telegram_type_table)
        {
            if (entry.type == type) return entry.name;
        }
        return "UNKNOWN";
    }

    TelegramType string_to_telegram_type(const char* str)
    {
        if (str == nullptr) return TELEGRAM_TYPE_UNKNOWN;
        for (const auto &entry : telegram_type_table)
        {
            const char *a = entry.name;
            const char *b = str;
            while (*a && *b && std::toupper(static_cast<unsigned char>(*b)) == *a) { a++; b++; }
            if (*a == 0 && *b == 0) return entry.type;
        }
        return TELEGRAM_TYPE_UNKNOWN;
    }

    uint8_t telegram_type_to_command(TelegramType type)
    {
        for (const auto &entry : telegram_type_table)
        {
            if (entry.type == type) return entry.command;
        }
        return 0xFF;
    }

    TelegramType command_to_telegram_type(uint8_t command)
    {
        for (const auto &entry : telegram_type_table)
        {
            if (entry.type != TELEGRAM_TYPE_UNKNOWN && entry.command == command) return entry.type;
        }
        return TELEGRAM_TYPE_UNKNOWN;
    }

    SiedleInHomeBusTelegram buildTelegram(TelegramType type, uint8_t destination, uint8_t source,
                                        uint8_t destination_bus, uint8_t source_bus)
    {
        return SiedleInHomeBusTelegram(telegram_type_to_command(type), destination, destination_bus, source, source_bus);
    }

    SiedleInHomeBusTelegram parseTelegram(uint32_t raw)
    {
        return SiedleInHomeBusTelegram(raw);
    }

    SiedleInHomeBusTelegram::SiedleInHomeBusTelegram(uint8_t command, uint8_t destination,
                                                   uint8_t destination_bus, uint8_t source,
                                                   uint8_t source_bus)
    {
        this->raw_ = (static_cast<uint32_t>(PROLOG)                << 29) |
                     (static_cast<uint32_t>(command         & 0x3F) << 23) |
                     (static_cast<uint32_t>(destination     & 0x1F) << 18) |
                     (static_cast<uint32_t>(destination_bus & 0x0F) << 14) |
                     (static_cast<uint32_t>(MIDDLE)                << 11) |
                     (static_cast<uint32_t>(source           & 0x1F) <<  6) |
                     (static_cast<uint32_t>(source_bus       & 0x0F) <<  2) |
                     static_cast<uint32_t>(EPILOG);
    }

    std::string SiedleInHomeBusTelegram::to_string() const
    {
        char buf[112];
        snprintf(buf, sizeof(buf), "Type: %s, Command: 0x%02X, Destination: 0x%X:0x%02X, Source: 0x%X:0x%02X",
            telegram_type_to_string(this->get_type()),
            this->get_command(), this->get_destination_bus(), this->get_destination(),
            this->get_source_bus(), this->get_source());
        return buf;
    }

    bool SiedleInHomeBusTelegram::has_unexpected_bits() const
    {
        bool unexpected = false;
        if (this->get_prolog() != PROLOG)
        {
            ESP_LOGW(TAG, "Unexpected prolog: 0x%02X (expected 0x%02X)", this->get_prolog(), PROLOG);
            unexpected = true;
        }
        if (this->get_middle() != MIDDLE)
        {
            ESP_LOGW(TAG, "Unexpected middle: 0x%02X (expected 0x%02X)", this->get_middle(), MIDDLE);
            unexpected = true;
        }
        if (this->get_epilog() != EPILOG)
        {
            ESP_LOGW(TAG, "Unexpected epilog: 0x%02X (expected 0x%02X)", this->get_epilog(), EPILOG);
            unexpected = true;
        }
        if (unexpected)
        {
            ESP_LOGW(TAG, "  in telegram: %s", this->to_string().c_str());
        }
        return unexpected;
    }

}  // namespace esphome::siedle_in_home_bus
