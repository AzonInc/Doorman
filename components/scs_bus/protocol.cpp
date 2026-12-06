#include "protocol.h"

#include <cctype>
#include <cstring>

namespace esphome::scs_bus
{
    struct TelegramEntry {
        TelegramType type;
        const char *name;
        uint8_t command;
        uint8_t payload;  // default parameter when building, used to tell types apart when parsing
    };

    static const TelegramEntry telegram_type_table[] = {
        {TELEGRAM_TYPE_UNKNOWN,               "UNKNOWN",               0x00, 0x00},
        {TELEGRAM_TYPE_DOOR_CALL,             "DOOR_CALL",             0xB0, 0x88},
        {TELEGRAM_TYPE_VIDEO_CALL,            "VIDEO_CALL",            0xB0, 0x98},
        {TELEGRAM_TYPE_OPEN_DOOR,             "OPEN_DOOR",             0x96, 0xA4},
        {TELEGRAM_TYPE_OPEN_DOOR_RELEASE,     "OPEN_DOOR_RELEASE",     0x96, 0xA0},
        {TELEGRAM_TYPE_OPEN_DOOR_DURING_CALL, "OPEN_DOOR_DURING_CALL", 0xB6, 0x98},
        {TELEGRAM_TYPE_VIDEO,                 "VIDEO",                 0x98, 0xA4},
        {TELEGRAM_TYPE_VIDEO_RELEASE,         "VIDEO_RELEASE",         0x98, 0xA0},
        {TELEGRAM_TYPE_HANDSHAKE,             "HANDSHAKE",             0xA0, 0x06},
        {TELEGRAM_TYPE_SESSION_START,         "SESSION_START",         0x91, 0x88},
        {TELEGRAM_TYPE_SESSION_ESTABLISHED,   "SESSION_ESTABLISHED",   0xB2, 0x88},
        {TELEGRAM_TYPE_START_TALKING,         "START_TALKING",         0xB3, 0x88},
        {TELEGRAM_TYPE_STOP_TALKING,          "STOP_TALKING",          0xB5, 0x88},
        {TELEGRAM_TYPE_FAVOURITE,             "FAVOURITE",             0xBD, 0xA0},
    };
    static constexpr size_t TELEGRAM_TYPE_COUNT = sizeof(telegram_type_table) / sizeof(telegram_type_table[0]);

    static const TelegramEntry *find_entry(TelegramType type)
    {
        for (const auto &entry : telegram_type_table)
        {
            if (entry.type == type) return &entry;
        }
        return nullptr;
    }

    static TelegramType decode_type(uint8_t command, uint8_t payload)
    {
        // Exact match on command and parameter first (open_door vs. open_door_release) ...
        for (size_t i = 1; i < TELEGRAM_TYPE_COUNT; i++)
        {
            if (telegram_type_table[i].command == command && telegram_type_table[i].payload == payload)
                return telegram_type_table[i].type;
        }
        // ... then the command alone
        for (size_t i = 1; i < TELEGRAM_TYPE_COUNT; i++)
        {
            if (telegram_type_table[i].command == command)
                return telegram_type_table[i].type;
        }
        return TELEGRAM_TYPE_UNKNOWN;
    }

    uint8_t telegram_checksum(const uint8_t *payload, uint8_t length)
    {
        uint8_t checksum = 0;
        for (uint8_t i = 0; i < length; i++) checksum ^= payload[i];
        return checksum;
    }

    TelegramData buildTelegram(TelegramType type, uint16_t address, int16_t payload)
    {
        const TelegramEntry *entry = find_entry(type);
        if (entry == nullptr || type == TELEGRAM_TYPE_UNKNOWN)
        {
            return TelegramData{};
        }

        uint8_t parameter = payload >= 0 ? static_cast<uint8_t>(payload) : entry->payload;
        uint32_t raw = (static_cast<uint32_t>(entry->command) << 24) |
                       (static_cast<uint32_t>(address) << 8) |
                       parameter;
        TelegramData data = parseTelegram(raw);
        data.type = type;
        return data;
    }

    TelegramData parseTelegram(uint32_t raw)
    {
        uint8_t bytes[4] = {
            static_cast<uint8_t>(raw >> 24),
            static_cast<uint8_t>(raw >> 16),
            static_cast<uint8_t>(raw >> 8),
            static_cast<uint8_t>(raw),
        };
        return parseTelegram(bytes, 4);
    }

    TelegramData parseTelegram(const uint8_t *payload, uint8_t length)
    {
        TelegramData data{};
        if (length > SCS_MAX_PAYLOAD_LENGTH) length = SCS_MAX_PAYLOAD_LENGTH;
        memcpy(data.data, payload, length);
        data.length = length;
        data.is_extended = length > 4;

        if (length >= 1) data.command = payload[0];
        if (length >= 3) data.address = (static_cast<uint16_t>(payload[1]) << 8) | payload[2];
        if (length >= 4) data.payload = payload[3];

        if (length == 4)
        {
            data.raw = (static_cast<uint32_t>(payload[0]) << 24) | (static_cast<uint32_t>(payload[1]) << 16) |
                       (static_cast<uint32_t>(payload[2]) << 8) | payload[3];
            data.type = decode_type(data.command, data.payload);
        }
        return data;
    }

    const char* telegram_type_to_string(TelegramType type)
    {
        const TelegramEntry *entry = find_entry(type);
        return entry != nullptr ? entry->name : "UNKNOWN";
    }

    TelegramType string_to_telegram_type(const char* str)
    {
        if (str == nullptr) return TELEGRAM_TYPE_UNKNOWN;
        for (const auto &entry : telegram_type_table)
        {
            const char *a = entry.name;
            const char *b = str;
            while (*a && *b && std::toupper(static_cast<unsigned char>(*b)) == *a) { a++; b++; }
            if (*a == '\0' && *b == '\0') return entry.type;
        }
        return TELEGRAM_TYPE_UNKNOWN;
    }

    void format_telegram_hex(const TelegramData &telegram, char *buf)
    {
        static const char HEX_CHARS[] = "0123456789ABCDEF";
        size_t pos = 0;
        for (uint8_t i = 0; i < telegram.length; i++)
        {
            buf[pos++] = HEX_CHARS[telegram.data[i] >> 4];
            buf[pos++] = HEX_CHARS[telegram.data[i] & 0x0F];
        }
        buf[pos] = '\0';
    }
}
