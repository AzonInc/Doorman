#include "scs_bus.h"

#include <cinttypes>
#include <cmath>

#include "esphome/core/log.h"

namespace esphome::scs_bus
{
    static const char *const TAG = "scs_bus";

    // Bit time at 9600 baud
    static constexpr float BIT_US = 1000000.0f / 9600.0f;
    // Allowed deviation of a pulse from the bit grid (MrMarble: +-20 us)
    static constexpr float BIT_TOLERANCE_US = 30.0f;
    // Silence after which a pulse burst is complete. Gaps up to ~0.9 ms were seen
    // inside a frame, ~3.5 ms between repetitions.
    static constexpr uint32_t BURST_GAP_US = 1500;
    // Minimum silence before repeating our own frame
    static constexpr uint32_t REPEAT_IDLE_US = 1500;
    // Gap between two bytes we send
    static constexpr uint32_t BYTE_GAP_US = 104;
    // No collision check right after releasing the bus
    static constexpr uint32_t RELEASE_BLANK_US = 15;
    static constexpr uint8_t MAX_RETRIES = 5;
    static constexpr size_t MAX_QUEUE = 8;
    static constexpr size_t MAX_BURST_PULSES = 1024;

    static void format_bytes_hex(const std::vector<uint8_t> &bytes, char *buf, size_t size)
    {
        static const char HEX_CHARS[] = "0123456789ABCDEF";
        size_t pos = 0;
        for (size_t i = 0; i < bytes.size() && pos + 3 < size; i++)
        {
            if (i > 0) buf[pos++] = ' ';
            buf[pos++] = HEX_CHARS[bytes[i] >> 4];
            buf[pos++] = HEX_CHARS[bytes[i] & 0x0F];
        }
        buf[pos] = '\0';
    }

    // -----------------------------------------------------------------------
    // Listener
    // -----------------------------------------------------------------------

    bool SCSBusBaseListener::matches(const TelegramData &telegram_data)
    {
        uint32_t listener_telegram = this->telegram_.value_or(0);
        if (listener_telegram != 0)
        {
            return telegram_data.raw == listener_telegram;
        }

        if (!this->type_.has_value() || telegram_data.type != this->type_.value())
        {
            return false;
        }

        // Not set or ADDRESS_ANY / 0xFF = any
        uint16_t address = this->address_.value_or(ADDRESS_ANY);
        uint8_t payload = this->payload_.value_or(0xFF);
        return (address == ADDRESS_ANY || telegram_data.address == address) &&
               (payload == 0xFF || telegram_data.payload == payload);
    }

    #ifdef USE_BINARY_SENSOR
    void SCSBusComponent::register_listener(SCSBusBinarySensorListener *listener)
    {
        this->listeners_.push_back(listener);
    }
    #endif

    // -----------------------------------------------------------------------
    // Receiving
    // -----------------------------------------------------------------------

    void IRAM_ATTR HOT SCSBusComponentStore::gpio_intr(SCSBusComponentStore *arg)
    {
        const uint32_t now = micros();
        arg->last_edge = now;

        if (arg->sending)
        {
            arg->in_pulse = false;
            return;
        }

        if (arg->rx_pin.digital_read())
        {
            // Start of a bus pulse
            arg->pulse_start = now;
            arg->in_pulse = true;
            return;
        }

        if (!arg->in_pulse) return;
        arg->in_pulse = false;

        // Too short = noise, too long = no SCS data pulse
        const uint32_t width = now - arg->pulse_start;
        if (width < PULSE_MIN_US || width > PULSE_MAX_US) return;

        const uint16_t head = arg->head;
        const uint16_t next = (head + 1) & (BUFFER_SIZE - 1);
        if (next == arg->tail)
        {
            arg->overflow = true;
            return;
        }
        arg->pulses[head] = arg->pulse_start;
        arg->head = next;
    }

    void SCSBusComponent::setup()
    {
        ESP_LOGCONFIG(TAG, "Running setup");

        uint32_t hash = fnv1_hash("scs_bus");
        this->pref_ = global_preferences->make_preference<SCSBusSettings>(hash, true);

        // Restore settings
        SCSBusSettings recovered{};
        if (!this->pref_.load(&recovered))
        {
            ESP_LOGW(TAG, "Unable to recover preferences");
        }
        else
        {
            this->entrance_address_ = recovered.entrance_address;
            this->second_entrance_address_ = recovered.second_entrance_address;
        }

        #ifdef USE_NUMBER
        if (this->entrance_address_number_ != nullptr)
        {
            this->entrance_address_number_->publish_state(this->entrance_address_);
        }
        if (this->second_entrance_address_number_ != nullptr)
        {
            this->second_entrance_address_number_->publish_state(this->second_entrance_address_);
        }
        #endif

        this->rx_pin_->setup();
        this->store_.rx_pin = this->rx_pin_->to_isr();
        this->rx_pin_->attach_interrupt(SCSBusComponentStore::gpio_intr, &this->store_, gpio::INTERRUPT_ANY_EDGE);

        this->tx_pin_->setup();
        this->tx_pin_->digital_write(false);

        this->burst_.reserve(256);
    }

    void SCSBusComponent::dump_config()
    {
        ESP_LOGCONFIG(TAG, "SCS Bus:");
        ESP_LOGCONFIG(TAG, "  Entrance Address: 0x%04X (%u)", this->entrance_address_, this->entrance_address_);
        ESP_LOGCONFIG(TAG, "  Second Entrance Address: 0x%04X (%u)", this->second_entrance_address_, this->second_entrance_address_);
        LOG_PIN("  RX Pin: ", this->rx_pin_);
        LOG_PIN("  TX Pin: ", this->tx_pin_);
        ESP_LOGCONFIG(TAG,
                      "  Repeat: %u x, interval %" PRIu32 " us\n"
                      "  Bus idle time before sending: %" PRIu32 " us\n"
                      "  Pulse width: %" PRIu32 " us\n"
                      "  Repeat filter: %" PRIu32 " ms",
                      this->repeat_, this->repeat_interval_us_, this->bus_idle_us_, this->pulse_width_us_,
                      this->repeat_filter_ms_);
        #ifdef USE_TEXT_SENSOR
        LOG_TEXT_SENSOR("  ", "Last Telegram", this->bus_telegram_text_sensor_);
        #endif
    }

    void SCSBusComponent::save_preferences()
    {
        SCSBusSettings settings{};
        settings.entrance_address = this->entrance_address_;
        settings.second_entrance_address = this->second_entrance_address_;

        if (!this->pref_.save(&settings))
        {
            ESP_LOGW(TAG, "Failed to save settings to flash memory.");
        }
    }

    void SCSBusComponent::loop()
    {
        this->process_pulses_();
        this->process_tx_();

        #ifdef USE_BINARY_SENSOR
        // Turn off binary sensors after auto_off
        const uint32_t now_millis = millis();
        for (auto &listener : this->listeners_)
        {
            if (listener->timer_ && static_cast<int32_t>(now_millis - listener->timer_) > 0)
            {
                listener->turn_off(&listener->timer_);
            }
        }
        #endif
    }

    void SCSBusComponent::process_pulses_()
    {
        auto &s = this->store_;

        if (s.overflow)
        {
            s.overflow = false;
            ESP_LOGW(TAG, "Pulse buffer overflow, data lost");
        }

        // Take pulses from the ring buffer and split them into bursts at gaps > BURST_GAP_US
        const uint16_t head = s.head;
        uint16_t tail = s.tail;
        while (tail != head)
        {
            const uint32_t t = s.pulses[tail];
            tail = (tail + 1) & (SCSBusComponentStore::BUFFER_SIZE - 1);

            if (!this->burst_.empty() && (t - this->burst_.back()) > BURST_GAP_US) this->decode_burst_();
            this->burst_.push_back(t);
            if (this->burst_.size() >= MAX_BURST_PULSES) this->decode_burst_();
        }
        s.tail = tail;

        // Decode the last burst once the bus is quiet
        if (!this->burst_.empty() && !s.in_pulse && (micros() - this->burst_.back()) > BURST_GAP_US)
        {
            this->decode_burst_();
        }
    }

    // Decodes a pulse burst (MrMarble/tegui-bus-protocol):
    // The first unused pulse is the start bit of a byte. A pulse at t0 + k * 104.17 us (k = 1..8)
    // means data bit k-1 = 0. A pulse in the stop bit (k = 9) is a framing error. The first pulse
    // after 9.5 bit times is the next start bit.
    void SCSBusComponent::decode_burst_()
    {
        const auto &p = this->burst_;
        std::vector<uint8_t> bytes;
        std::vector<bool> valid;

        size_t i = 0;
        while (i < p.size())
        {
            const uint32_t t0 = p[i];
            uint8_t value = 0xFF;
            bool ok = true;
            size_t j = i + 1;
            for (; j < p.size(); j++)
            {
                const float dt = static_cast<float>(p[j] - t0);
                if (dt > 9.5f * BIT_US) break;
                const int slot = static_cast<int>((dt + BIT_US / 2.0f) / BIT_US);
                if (slot == 0) continue;  // double pulse right after the start bit
                if (fabsf(dt - slot * BIT_US) > BIT_TOLERANCE_US) ok = false;
                if (slot <= 8)
                {
                    value &= ~(1 << (slot - 1));
                }
                else
                {
                    ok = false;  // pulse in the stop bit
                }
            }
            bytes.push_back(value);
            valid.push_back(ok);
            i = j;
        }

        this->burst_.clear();
        if (!bytes.empty()) this->parse_bytes_(bytes, valid);
    }

    void SCSBusComponent::parse_bytes_(const std::vector<uint8_t> &bytes, const std::vector<bool> &valid)
    {
        bool found_any = false;
        size_t k = 0;
        while (k < bytes.size())
        {
            if (bytes[k] != SCS_START_BYTE)
            {
                k++;
                continue;
            }

            // Find an end byte with a matching checksum (0xA3 may also appear in the payload)
            bool found = false;
            for (size_t e = k + 3; e < bytes.size() && (e - k + 1) <= SCS_MAX_FRAME_LENGTH; e++)
            {
                if (bytes[e] != SCS_END_BYTE) continue;

                const uint8_t length = static_cast<uint8_t>(e - k - 2);
                if (telegram_checksum(&bytes[k + 1], length) != bytes[e - 1]) continue;

                bool frame_ok = true;
                for (size_t m = k; m <= e; m++) frame_ok &= valid[m];

                std::vector<uint8_t> frame(bytes.begin() + k, bytes.begin() + e + 1);
                const bool acknowledged = (e + 1 < bytes.size() && bytes[e + 1] == SCS_ACK_BYTE);

                if (frame_ok)
                {
                    const uint32_t now = millis();
                    // Repetitions of the same frame (3x, ~10.8 ms apart) are reported once
                    if (this->repeat_filter_ms_ > 0 && frame == this->last_frame_ &&
                        (now - this->last_frame_ms_) < this->repeat_filter_ms_)
                    {
                        this->last_frame_ms_ = now;
                    }
                    else
                    {
                        this->last_frame_ = frame;
                        this->last_frame_ms_ = now;

                        TelegramData telegram_data = parseTelegram(&bytes[k + 1], length);
                        telegram_data.acknowledged = acknowledged;
                        this->received_telegram_(telegram_data);
                    }
                }
                else
                {
                    char buf[SCS_MAX_FRAME_LENGTH * 3 + 1];
                    format_bytes_hex(frame, buf, sizeof(buf));
                    ESP_LOGW(TAG, "Frame with bit timing errors dropped: %s", buf);
                }

                found = true;
                found_any = true;
                k = e + 1 + (acknowledged ? 1 : 0);
                break;
            }
            if (!found) k++;
        }

        if (!found_any)
        {
            char buf[SCS_MAX_FRAME_LENGTH * 3 + 1];
            format_bytes_hex(bytes, buf, sizeof(buf));
            ESP_LOGD(TAG, "Undecoded data (%u bytes): %s", static_cast<unsigned>(bytes.size()), buf);
        }
    }

    void SCSBusComponent::received_telegram_(const TelegramData &telegram_data)
    {
        char hex_buf[TELEGRAM_HEX_BUFFER_SIZE];
        format_telegram_hex(telegram_data, hex_buf);

        ESP_LOGD(TAG, "Received telegram 0x%s", hex_buf);
        ESP_LOGD(TAG, "  Type: %s", telegram_type_to_string(telegram_data.type));
        if (telegram_data.length >= 4)
        {
            ESP_LOGD(TAG, "  Address: 0x%04X (%u)", telegram_data.address, telegram_data.address);
            ESP_LOGD(TAG, "  Payload: 0x%02X", telegram_data.payload);
        }
        if (telegram_data.is_extended) ESP_LOGD(TAG, "  Extended: yes");
        if (telegram_data.acknowledged) ESP_LOGD(TAG, "  Acknowledged: yes");

        #ifdef USE_SCS_BUS_RECEIVED_TELEGRAM_CALLBACK
        this->received_telegram_callback_.call(telegram_data);
        #endif

        for (auto *remote_listener : this->remote_listeners_)
        {
            remote_listener->on_telegram(telegram_data);
        }

        #ifdef USE_BINARY_SENSOR
        for (auto &listener : this->listeners_)
        {
            if (listener->matches(telegram_data))
            {
                listener->turn_on(&listener->timer_, listener->auto_reset_);
            }
        }
        #endif

        #ifdef USE_TEXT_SENSOR
        if (this->bus_telegram_text_sensor_ != nullptr)
        {
            this->bus_telegram_text_sensor_->publish_state(hex_buf);
        }
        #endif
    }

    // -----------------------------------------------------------------------
    // Sending
    // -----------------------------------------------------------------------

    void SCSBusComponent::send_telegram(TelegramType type, uint16_t address, int16_t payload, uint8_t repeat)
    {
        if (type == TELEGRAM_TYPE_UNKNOWN)
        {
            ESP_LOGE(TAG, "Cannot send telegram of type UNKNOWN");
            return;
        }
        this->send_telegram(buildTelegram(type, address, payload), repeat);

        // The indoor station releases the door opener with a second frame (MrMarble)
        if (type == TELEGRAM_TYPE_OPEN_DOOR && payload < 0)
        {
            this->send_telegram(buildTelegram(TELEGRAM_TYPE_OPEN_DOOR_RELEASE, address), repeat);
        }
    }

    void SCSBusComponent::send_telegram(uint32_t telegram, uint8_t repeat)
    {
        this->send_telegram(parseTelegram(telegram), repeat);
    }

    void SCSBusComponent::send_telegram(const TelegramData &telegram_data, uint8_t repeat)
    {
        if (telegram_data.length == 0)
        {
            ESP_LOGE(TAG, "Cannot send empty telegram");
            return;
        }

        char hex_buf[TELEGRAM_HEX_BUFFER_SIZE];
        format_telegram_hex(telegram_data, hex_buf);
        ESP_LOGD(TAG, "Sending telegram 0x%s (%s)", hex_buf, telegram_type_to_string(telegram_data.type));

        this->send_payload(std::vector<uint8_t>(telegram_data.data, telegram_data.data + telegram_data.length), repeat);
    }

    void SCSBusComponent::send_payload(const std::vector<uint8_t> &payload, uint8_t repeat)
    {
        if (payload.empty() || payload.size() > SCS_MAX_PAYLOAD_LENGTH)
        {
            ESP_LOGE(TAG, "Invalid payload length: %u", static_cast<unsigned>(payload.size()));
            return;
        }
        if (this->tx_queue_.size() >= MAX_QUEUE)
        {
            ESP_LOGW(TAG, "Send queue full, telegram dropped");
            return;
        }

        TxJob job;
        job.frame.reserve(payload.size() + 3);
        job.frame.push_back(SCS_START_BYTE);
        job.frame.insert(job.frame.end(), payload.begin(), payload.end());
        job.frame.push_back(telegram_checksum(payload.data(), static_cast<uint8_t>(payload.size())));
        job.frame.push_back(SCS_END_BYTE);
        job.remaining = repeat > 0 ? repeat : this->repeat_;
        job.retries = 0;
        job.next_us = micros();
        job.first = true;
        this->tx_queue_.push_back(std::move(job));
        this->high_freq_.start();
    }

    void SCSBusComponent::process_tx_()
    {
        if (this->tx_queue_.empty())
        {
            this->high_freq_.stop();
            return;
        }

        auto &job = this->tx_queue_.front();
        const uint32_t now = micros();
        if (static_cast<int32_t>(now - job.next_us) < 0) return;

        // Wait for a longer silence before the first transmission, so we do not
        // send between the repetitions of another device
        const uint32_t idle_needed = job.first ? this->bus_idle_us_ : REPEAT_IDLE_US;
        if (this->store_.in_pulse || (now - this->store_.last_edge) < idle_needed || !this->burst_.empty()) return;

        const uint32_t start = micros();
        if (!this->transmit_frame_(job.frame))
        {
            job.retries++;
            if (job.retries > MAX_RETRIES)
            {
                ESP_LOGW(TAG, "Collision, giving up after %u retries", MAX_RETRIES);
                this->tx_queue_.pop_front();
                return;
            }
            const uint32_t backoff_us = 5000 + random_uint32() % 15000;
            ESP_LOGD(TAG, "Collision, retry %u in %" PRIu32 " us", job.retries, backoff_us);
            job.next_us = micros() + backoff_us;
            job.first = true;
            return;
        }

        job.first = false;
        if (--job.remaining == 0)
        {
            this->tx_queue_.pop_front();
        }
        else
        {
            job.next_us = start + this->repeat_interval_us_;
        }
    }

    // Waits until target_us. With check_collision, returns false as soon as another
    // device loads the bus.
    bool SCSBusComponent::wait_until_(uint32_t target_us, bool check_collision)
    {
        while (static_cast<int32_t>(micros() - target_us) < 0)
        {
            if (check_collision && this->rx_pin_->digital_read()) return false;
        }
        return true;
    }

    bool SCSBusComponent::transmit_frame_(const std::vector<uint8_t> &frame)
    {
        this->store_.sending = true;
        bool ok = true;

        uint32_t byte_start = micros() + 20;
        for (uint8_t value : frame)
        {
            {
                // Send one byte (~1 ms) without interruption to keep the 34 us pulses exact
                InterruptLock lock;

                // Bit 0 = start bit, 1-8 = data (LSB first), 9 = stop bit
                for (uint8_t bit = 0; bit < 10 && ok; bit++)
                {
                    const uint32_t slot = byte_start + bit_offset_us_(bit);
                    if (!this->wait_until_(slot, true))
                    {
                        ok = false;
                        break;
                    }
                    const bool pulse = (bit == 0) || (bit <= 8 && !((value >> (bit - 1)) & 0x01));
                    if (pulse)
                    {
                        this->tx_pin_->digital_write(true);
                        this->wait_until_(slot + this->pulse_width_us_, false);
                        this->tx_pin_->digital_write(false);
                        this->wait_until_(slot + this->pulse_width_us_ + RELEASE_BLANK_US, false);
                    }
                }
                // Wait for the end of the stop bit and keep checking for collisions
                if (ok && !this->wait_until_(byte_start + bit_offset_us_(10), true)) ok = false;
            }
            if (!ok) break;
            byte_start += bit_offset_us_(10) + BYTE_GAP_US;
        }

        this->tx_pin_->digital_write(false);
        this->store_.in_pulse = false;
        this->store_.last_edge = micros();
        this->store_.sending = false;
        return ok;
    }
}
