#pragma once

#include <cstddef>
#include <cstdint>

namespace esphome::scs_bus
{
    // SCS frame: [0xA8, payload..., checksum, 0xA3], checksum = XOR of all payload bytes.
    // Standard frames carry 4 payload bytes, extended frames 8.
    static constexpr uint8_t SCS_START_BYTE = 0xA8;
    static constexpr uint8_t SCS_END_BYTE = 0xA3;
    static constexpr uint8_t SCS_ACK_BYTE = 0xA5;
    static constexpr uint8_t SCS_MAX_FRAME_LENGTH = 32;
    static constexpr uint8_t SCS_MAX_PAYLOAD_LENGTH = SCS_MAX_FRAME_LENGTH - 3;

    // Named commands of Tegui / BTicino door entry systems (MrMarble/tegui-bus-protocol).
    // Standard payload layout: [command, address high, address low, parameter]
    enum TelegramType {
        TELEGRAM_TYPE_UNKNOWN,
        TELEGRAM_TYPE_DOOR_CALL,              // B0 aaaa 88  ring from the street
        TELEGRAM_TYPE_VIDEO_CALL,             // B0 aaaa 98  video button handshake (unverified)
        TELEGRAM_TYPE_OPEN_DOOR,              // 96 aaaa A4  lock button, idle
        TELEGRAM_TYPE_OPEN_DOOR_RELEASE,      // 96 aaaa A0  follow-up after open_door
        TELEGRAM_TYPE_OPEN_DOOR_DURING_CALL,  // B6 aaaa 98  lock button during a call
        TELEGRAM_TYPE_VIDEO,                  // 98 aaaa A4  video button (camera on)
        TELEGRAM_TYPE_VIDEO_RELEASE,          // 98 aaaa A0  follow-up after video (unverified)
        TELEGRAM_TYPE_HANDSHAKE,              // A0 aaaa nn  video button handshake, nn = monitor (unverified)
        TELEGRAM_TYPE_SESSION_START,          // 91 aaaa 88  start of a session, from the monitor
        TELEGRAM_TYPE_SESSION_ESTABLISHED,    // B2 aaaa 88  start of a session, from the panel
        TELEGRAM_TYPE_START_TALKING,          // B3 aaaa 88  handset up
        TELEGRAM_TYPE_STOP_TALKING,           // B5 aaaa 88  handset down (monitor) / session timeout (panel)
        TELEGRAM_TYPE_FAVOURITE,              // BD aaaa A0  favourite button
    };

    struct TelegramData {
        // Payload b1..b4 of a standard frame as one value, e.g. 0xB0A06F88. 0 for other lengths.
        uint32_t raw = 0;
        TelegramType type = TELEGRAM_TYPE_UNKNOWN;
        uint8_t command = 0;   // b1
        uint16_t address = 0;  // b2 b3
        uint8_t payload = 0;   // b4
        bool is_extended = false;
        // true if the receiver acknowledged the frame with 0xA5 (SCS lighting)
        bool acknowledged = false;

        // Payload bytes without start byte, checksum and end byte
        uint8_t length = 0;
        uint8_t data[SCS_MAX_PAYLOAD_LENGTH]{};
    };

    // payload < 0 uses the default parameter of the type
    TelegramData buildTelegram(TelegramType type, uint16_t address = 0, int16_t payload = -1);
    TelegramData parseTelegram(uint32_t raw);
    TelegramData parseTelegram(const uint8_t *payload, uint8_t length);

    uint8_t telegram_checksum(const uint8_t *payload, uint8_t length);

    // Address that matches every telegram (binary sensors) and marks "not set" (65535)
    static constexpr uint16_t ADDRESS_ANY = 0xFFFF;

    const char* telegram_type_to_string(TelegramType type);
    TelegramType string_to_telegram_type(const char* str);

    // Writes "B0A06F88" for standard frames, otherwise all payload bytes. buf needs 2 * 29 + 1 bytes.
    static constexpr size_t TELEGRAM_HEX_BUFFER_SIZE = SCS_MAX_PAYLOAD_LENGTH * 2 + 1;
    void format_telegram_hex(const TelegramData &telegram, char *buf);
}
