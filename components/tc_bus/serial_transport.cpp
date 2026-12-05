#include "serial_transport.h"

#ifdef USE_TC_BUS_SERIAL_TRANSPORT

#include <algorithm>
#include <cstring>

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome::tc_bus
{
    static const char *const TAG = "tc_bus.serial";

    void SerialTransport::setup_transport_()
    {
        #ifdef USE_TC_BUS_SERIAL_UART
        if (this->uart_ != nullptr)
        {
            return;
        }
        #endif

        this->uart_num_ = logger::global_logger->get_uart_num();
        this->uart_selection_ = logger::global_logger->get_uart();
    }

    void SerialTransport::dump_transport_(const char *tag)
    {
        #ifdef USE_TC_BUS_SERIAL_UART
        if (this->uart_ != nullptr)
        {
            ESP_LOGCONFIG(tag, "  Port: UART");
            return;
        }
        #endif

        ESP_LOGCONFIG(tag, "  Port: Logger");
    }

    void SerialTransport::poll_transport_()
    {
        uint8_t data[64];
        const size_t length = this->read_bytes_(data, sizeof(data));

        for (size_t i = 0; i < length; i++)
        {
            this->process_byte_(data[i]);
        }

        // Only time out if nothing was read, so a blocked loop does not discard buffered frames
        if (length > 0)
        {
            this->last_byte_time_ = millis();
        }
        else if (this->in_frame_ && millis() - this->last_byte_time_ > FRAME_TIMEOUT_MS)
        {
            ESP_LOGV(TAG, "Incomplete frame discarded");
            this->in_frame_ = false;
        }
    }

    void SerialTransport::process_byte_(uint8_t byte)
    {
        if (byte == FRAME_START)
        {
            this->rx_length_ = 0;
            this->in_frame_ = true;
            return;
        }

        if (!this->in_frame_)
        {
            return;
        }

        if (byte == FRAME_END)
        {
            this->in_frame_ = false;
            this->rx_buffer_[this->rx_length_] = '\0';
            this->on_frame_(this->rx_buffer_, this->rx_length_);
            return;
        }

        if (this->rx_length_ >= MAX_PAYLOAD_SIZE)
        {
            ESP_LOGW(TAG, "Frame too long, discarded");
            this->in_frame_ = false;
            return;
        }

        this->rx_buffer_[this->rx_length_++] = static_cast<char>(byte);
    }

    bool SerialTransport::send_frame_(const char *payload, size_t length, bool linebreak)
    {
        if (length > MAX_PAYLOAD_SIZE)
        {
            return false;
        }

        // Written at once so that log messages cannot end up inside of a frame
        uint8_t frame[MAX_PAYLOAD_SIZE + 3];
        size_t size = 0;

        frame[size++] = FRAME_START;
        memcpy(&frame[size], payload, length);
        size += length;
        frame[size++] = FRAME_END;

        if (linebreak)
        {
            frame[size++] = '\n';
        }

        return this->write_bytes_(frame, size);
    }

    bool SerialTransport::send_telegram_frame_(char prefix, const TelegramData &telegram_data)
    {
        char payload[10];
        payload[0] = prefix;
        format_telegram_hex(telegram_data.raw, telegram_data.is_long, telegram_data.type, &payload[1]);

        return this->send_frame_(payload, strlen(payload), true);
    }

    bool SerialTransport::parse_telegram_frame_(const char *payload, size_t length, TelegramData &telegram_data)
    {
        if (length < 2 || payload[0] != ' ')
        {
            return false;
        }

        const size_t digits = length - 1;
        if (digits > 4 && digits != 8)
        {
            return false;
        }

        uint32_t raw = 0;
        for (size_t i = 1; i < length; i++)
        {
            const char c = payload[i];
            uint8_t value;

            if (c >= '0' && c <= '9')
            {
                value = c - '0';
            }
            else if (c >= 'A' && c <= 'F')
            {
                value = 10 + (c - 'A');
            }
            else if (c >= 'a' && c <= 'f')
            {
                value = 10 + (c - 'a');
            }
            else
            {
                return false;
            }

            raw = (raw << 4) | value;
        }

        telegram_data = parseTelegram(raw, digits == 8, false);
        return true;
    }

    size_t SerialTransport::read_bytes_(uint8_t *data, size_t size)
    {
        #ifdef USE_TC_BUS_SERIAL_UART
        if (this->uart_ != nullptr)
        {
            const size_t available = std::min(static_cast<size_t>(this->uart_->available()), size);
            return (available > 0 && this->uart_->read_array(data, available)) ? available : 0;
        }
        #endif

        int length = 0;

        switch (this->uart_selection_)
        {
            case logger::UART_SELECTION_UART0:
            case logger::UART_SELECTION_UART1:
            #ifdef USE_ESP32_VARIANT_ESP32
            case logger::UART_SELECTION_UART2:
            #endif
                length = uart_read_bytes(this->uart_num_, data, size, 0);
                break;

            #if defined(USE_LOGGER_USB_CDC) && defined(CONFIG_ESP_CONSOLE_USB_CDC)
            case logger::UART_SELECTION_USB_CDC:
                if (esp_usb_console_available_for_read() > 0)
                {
                    length = esp_usb_console_read_buf(reinterpret_cast<char *>(data), size);
                }
                break;
            #endif

            #ifdef USE_LOGGER_USB_SERIAL_JTAG
            case logger::UART_SELECTION_USB_SERIAL_JTAG:
                length = usb_serial_jtag_read_bytes(data, size, 0);
                break;
            #endif

            default:
                break;
        }

        return length > 0 ? static_cast<size_t>(length) : 0;
    }

    bool SerialTransport::write_bytes_(const uint8_t *data, size_t size)
    {
        #ifdef USE_TC_BUS_SERIAL_UART
        if (this->uart_ != nullptr)
        {
            this->uart_->write_array(data, size);
            return true;
        }
        #endif

        int length = 0;

        switch (this->uart_selection_)
        {
            case logger::UART_SELECTION_UART0:
            case logger::UART_SELECTION_UART1:
            #ifdef USE_ESP32_VARIANT_ESP32
            case logger::UART_SELECTION_UART2:
            #endif
                length = uart_write_bytes(this->uart_num_, data, size);
                break;

            #if defined(USE_LOGGER_USB_CDC) && defined(CONFIG_ESP_CONSOLE_USB_CDC)
            case logger::UART_SELECTION_USB_CDC:
                length = esp_usb_console_write_buf(reinterpret_cast<const char *>(data), size);
                break;
            #endif

            #ifdef USE_LOGGER_USB_SERIAL_JTAG
            case logger::UART_SELECTION_USB_SERIAL_JTAG:
                // Do not block the loop if no computer is attached
                if (usb_serial_jtag_is_connected())
                {
                    length = usb_serial_jtag_write_bytes(data, size, pdMS_TO_TICKS(20));
                }
                break;
            #endif

            default:
                break;
        }

        return length == static_cast<int>(size);
    }
}

#endif
