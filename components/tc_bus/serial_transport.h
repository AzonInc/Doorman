#pragma once

#include "esphome/core/defines.h"

#ifdef USE_TC_BUS_SERIAL_TRANSPORT

#include <cstddef>
#include <cstdint>

#include <driver/uart.h>
#ifdef USE_LOGGER_USB_SERIAL_JTAG
#include <driver/usb_serial_jtag.h>
#endif
#if defined(USE_LOGGER_USB_CDC) && defined(CONFIG_ESP_CONSOLE_USB_CDC)
#include <esp_private/usb_console.h>
#endif

#include "esphome/components/logger/logger.h"
#include "esphome/components/tc_bus/protocol.h"

#ifdef USE_TC_BUS_SERIAL_UART
#include "esphome/components/uart/uart_component.h"
#endif

namespace esphome::tc_bus
{
    // Frame based serial link shared by the components which expose the bus to a computer.
    // Frame format: SOH (0x01), payload, EOT (0x04)
    //
    // Uses the logger port unless a dedicated UART is set.
    class SerialTransport
    {
    public:
        #ifdef USE_TC_BUS_SERIAL_UART
        void set_uart(uart::UARTComponent *uart) { this->uart_ = uart; }
        #endif

    protected:
        static constexpr uint8_t FRAME_START = 0x01;
        static constexpr uint8_t FRAME_END = 0x04;
        static constexpr size_t MAX_PAYLOAD_SIZE = 32;
        static constexpr uint32_t FRAME_TIMEOUT_MS = 500;

        // Called for every complete frame, payload is null-terminated
        virtual void on_frame_(const char *payload, size_t length) = 0;

        void setup_transport_();
        void dump_transport_(const char *tag);
        void poll_transport_();

        bool send_frame_(const char *payload, size_t length, bool linebreak);
        bool send_telegram_frame_(char prefix, const TelegramData &telegram_data);

        // Parses "<space><hex>". Accepts 1 to 4 digits (short) or 8 digits (long).
        static bool parse_telegram_frame_(const char *payload, size_t length, TelegramData &telegram_data);

    private:
        size_t read_bytes_(uint8_t *data, size_t size);
        bool write_bytes_(const uint8_t *data, size_t size);
        void process_byte_(uint8_t byte);

        #ifdef USE_TC_BUS_SERIAL_UART
        uart::UARTComponent *uart_{nullptr};
        #endif
        uart_port_t uart_num_{UART_NUM_0};
        logger::UARTSelection uart_selection_{logger::UART_SELECTION_UART0};

        uint32_t last_byte_time_{0};
        char rx_buffer_[MAX_PAYLOAD_SIZE + 1];
        uint8_t rx_length_{0};
        bool in_frame_{false};
    };
}

#endif
