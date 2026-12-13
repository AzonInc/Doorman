#pragma once

#include "esphome/components/tc_bus/tc_bus.h"
#include "esphome/components/tc_bus/protocol.h"
#include "esphome/components/tc_bus/queue.h"
#include "util.h"

#include "esphome/core/application.h"
#include "esphome/core/defines.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include "esphome/core/component.h"
#include "esphome/core/helpers.h"
#include "esphome/core/preferences.h"

#ifdef USE_BINARY_SENSOR
#include "esphome/components/binary_sensor/binary_sensor.h"
#endif
#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#ifdef USE_SELECT
#include "esphome/components/select/select.h"
#endif
#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif
#ifdef USE_SWITCH
#include "esphome/components/switch/switch.h"
#endif

namespace esphome::tc_bus
{
    // Queue configuration - max pending flows across all instances
    static constexpr size_t FLOW_QUEUE_SIZE = 10;

    static const char* FLOW_QUEUE_TAG = "tc_bus_device.flow_queue";

    static constexpr uint32_t CALL_TIMEOUT_MS = 60000;
    static constexpr uint32_t CALL_TIME_LIMIT_MS = 120000;

    static constexpr uint16_t ACK_TIMEOUT_MS = 30;

    // Write verification: a written memory block is read back and compared
    static constexpr uint8_t WRITE_VERIFY_MAX_TRIES = 6;
    static constexpr uint32_t WRITE_VERIFY_TIMEOUT_MS = 3000;
    static constexpr uint32_t WRITE_VERIFY_GROUP_DELAY_MS = 500;
    static constexpr uint32_t WRITE_VERIFY_ACK_TIMEOUT_MS = 1500;
    static constexpr uint8_t WRITE_VERIFY_MAX_BLOCKS = 3;

    enum FlowType
    {
        FLOW_NONE,
        FLOW_READ_MEMORY,
        FLOW_READ_MEMORY_UPDATE,
        FLOW_IDENTIFY_DEVICE,
        FLOW_ERROR_PROTOCOL,
        FLOW_WRITE_MEMORY_VERIFY
    };

    enum class CallState : uint8_t {
        IDLE = 0,
        OUT_CHECK_DST = 1,
        OUT_RINGING = 2,
        IN_RINGING = 3,
        IN_WAIT_FOR_INIT = 4,
        CONNECTED = 5,
        LINE_BUSY = 6,
    };

#ifdef USE_BINARY_SENSOR
    class TCBusDeviceListener
    {
    public:
        template<typename T> void set_type(T type) { this->type_ = type; }
        template<typename T> void set_address(T address) { this->address_ = address; }
        template<typename T> void set_payload(T payload) { this->payload_ = payload; }

        void set_auto_reset(uint16_t auto_reset) { this->auto_reset_ = auto_reset; }

        virtual void turn_on(uint32_t *timer, uint16_t auto_reset) {};
        virtual void turn_off(uint32_t *timer) {};

        uint32_t timer_;
        uint16_t auto_reset_;

        TemplatableValue<TelegramType> type_{};
        TemplatableValue<uint8_t> address_{};
        TemplatableValue<uint32_t> payload_{};
    };
#endif

    struct TCBusDeviceFlowQueueItem;

    // Stored in front of the cached device memory
    struct TCBusDeviceMemoryCacheHeader
    {
        uint32_t serial_number;
        uint32_t timestamp;
        uint16_t size;
        uint8_t model;
        uint8_t version;
    } __attribute__((packed));

    static const uint8_t MEMORY_CACHE_VERSION = 1;
    // Without a valid time the age of the cache is unknown, the memory is read after this uptime
    static const uint32_t MEMORY_CACHE_TIME_WAIT_MS = 300000;
    // 2025-01-01, everything before is no synchronized time
    static const uint32_t MEMORY_CACHE_MIN_VALID_TIME = 1735689600UL;

    struct TCBusDeviceSettings
    {
        Model model;
        uint32_t serial_number = 0;
        uint32_t parallel_serial_number = 0;
        uint8_t address = 0;
        uint8_t address_divider = 0;
        uint8_t door_readiness_duration = 7;
        uint8_t call_time_duration = 7;
        uint8_t door_opener_duration = 4;
        bool address_lock = false;
        bool use_long_door_opener_protocol = false;
        bool auto_answer_call = false;
        bool calling_requires_door_readiness = false;
        bool door_opener_requires_door_readiness = false;
        bool door_opener_requires_active_call = false;
        bool call_time_unlimited = false;
    };

    class TCBusDeviceComponent : public Component, public TCBusRemoteListener
    {
#ifdef USE_SELECT
        SUB_SELECT(model);
        SUB_SELECT(ringtone_entrance_door_call);
        SUB_SELECT(ringtone_second_entrance_door_call);
        SUB_SELECT(ringtone_floor_call);
        SUB_SELECT(ringtone_internal_call);

        SUB_SELECT(function_button_action);
        SUB_SELECT(light_button_action);
        SUB_SELECT(acknowledge_tone);
#endif
#ifdef USE_NUMBER
        SUB_NUMBER(serial_number);
        SUB_NUMBER(parallel_serial_number);
        SUB_NUMBER(address);

        SUB_NUMBER(volume_handset_door_call);
        SUB_NUMBER(volume_handset_internal_call);
        SUB_NUMBER(volume_ringtone);

        SUB_NUMBER(address_divider);
        SUB_NUMBER(door_readiness_duration);
        SUB_NUMBER(call_time_duration);
        SUB_NUMBER(door_opener_duration);

        SUB_NUMBER(vas_address_divider);
        SUB_NUMBER(video_brightness);
        SUB_NUMBER(video_contrast);
        SUB_NUMBER(video_hue);
        SUB_NUMBER(video_duration);
        SUB_NUMBER(function_button_serial_number);
        SUB_NUMBER(parallel_serial_number_2);
        SUB_NUMBER(function_button_led_serial_number);
        SUB_NUMBER(function_button_led_control_function_1);
        SUB_NUMBER(function_button_led_control_function_2);
        SUB_NUMBER(ring_duration);
        SUB_NUMBER(volume_speech);
        SUB_NUMBER(volume_acknowledge_tone);
#endif
#ifdef USE_SWITCH
        SUB_SWITCH(use_long_door_opener_protocol);
        SUB_SWITCH(ringtone_mute);
        SUB_SWITCH(auto_answer_call);
        SUB_SWITCH(calling_requires_door_readiness);
        SUB_SWITCH(door_opener_requires_door_readiness);
        SUB_SWITCH(door_opener_requires_active_call);
        SUB_SWITCH(address_lock);
        SUB_SWITCH(call_time_unlimited);

        SUB_SWITCH(ringtone_selection_lock);
        SUB_SWITCH(ringtone_mute_button_lock);
        SUB_SWITCH(ambient_light_in_standby);
        SUB_SWITCH(ambient_light_manual_lock);
        SUB_SWITCH(ambient_light_on_call);
        SUB_SWITCH(separate_call_volumes);
        SUB_SWITCH(door_opener_automatic_delay);
        SUB_SWITCH(floor_door_opener);
        SUB_SWITCH(push_to_talk);
        SUB_SWITCH(video_privacy_lock);
        SUB_SWITCH(function_button_led);
        SUB_SWITCH(video_on_parallel_call);
        SUB_SWITCH(door_opener_led_blink_in_call);
        SUB_SWITCH(floor_video);
        SUB_SWITCH(light_function);
        SUB_SWITCH(programming_lock);
#endif
#ifdef USE_BUTTON
        SUB_BUTTON(read_memory);
        SUB_BUTTON(identify_device);
#endif
#ifdef USE_BINARY_SENSOR
        SUB_BINARY_SENSOR(door_opener);
#endif

    public:

        void set_internal_id(const std::string &internal_id) { this->internal_id_.assign(internal_id); }
        void set_tc_bus_component(TCBusComponent *bus) { this->tc_bus_ = bus; }
        
        void set_auto_configuration(bool auto_configuration) { this->auto_configuration_ = auto_configuration; }
        void set_memory_cache_max_age(uint32_t seconds) { this->memory_cache_max_age_ = seconds; }
        void set_virtual(bool virtual_device) { this->virtual_ = virtual_device; }
        bool is_virtual() const { return this->virtual_; }

        void set_serial_number(uint32_t serial_number, bool save = true);
        void set_model(Model model, bool save = true);
        void set_device_group(DeviceGroup device_group) { this->device_group_ = device_group; }

        void set_current_flow(FlowType type) { this->current_flow_ = type; }

        const ModelData& get_model_data() const { return this->model_data_; };

        float get_setup_priority() const override { return setup_priority::BUS - 1.0f; }
        void setup() override;
        void dump_config() override;
        void loop() override;

        // Telegram handling
        bool on_receive(const TelegramData& telegram_data, TelegramSource source) override;
        TelegramData send_telegram(TelegramType type, uint8_t address = 0, uint32_t payload = 0, uint32_t serial_number = 0);

        // Telegram binary listeners
        #ifdef USE_BINARY_SENSOR
        void register_listener(TCBusDeviceListener *listener);
        #endif

        // Call handling
        void call(uint32_t destination, bool internal);
        void answer_call();
        void end_call();
        bool reset_call();

        // Door opener
        void open_door();

        // Flow Queue Management
        static void process_flow_queue();
        static void enqueue_flow(FlowType type, TCBusDeviceComponent *component, uint8_t index = 0);
        void complete_current_flow();

        // Flow: Memory reading
        void read_memory();
        void read_memory_update(uint8_t index, uint8_t page = 0, uint8_t block_count = 1);
        bool read_setting(SettingType type);
        void read_selected_memory_block();
        void read_selected_memory_page();
        bool write_memory();

        uint32_t get_memory_bits(uint8_t index, uint8_t start_bit, uint8_t length = 8, uint8_t side = 0);
        uint8_t get_memory_byte(uint8_t index, uint8_t side = 0);
        uint8_t set_memory_bits(uint8_t index, uint8_t start_bit, uint8_t length, uint32_t value, uint8_t side = 0);
        bool get_memory_bit(uint8_t index, uint8_t start_bit, uint8_t side = 0);
        bool reallocate_memory_buffer();
        bool clear_memory_buffer();
        bool memory_buffer_ready() { return this->memory_buffer_ready_; }
        void print_memory_buffer();

        // Flow: Identify model
        void identify_device();

        // Bus Device Settings
        bool supports_setting(SettingType type);
        uint32_t get_setting(SettingType type, bool translate = true);
        bool update_setting(SettingType type, uint32_t new_value, bool reset = true, bool translate = true);
        void publish_settings();

        uint8_t get_doorbell_button_rows();
        uint8_t get_doorbell_button_memory_index(uint8_t row, uint8_t col, uint8_t side = 0);
        DoorbellButtonConfig get_doorbell_button(uint8_t row) { return get_doorbell_button(row, 1, 0); }
        DoorbellButtonConfig get_doorbell_button(uint8_t row, uint8_t col, uint8_t side = 0);
        bool update_doorbell_button(uint8_t row, const DoorbellButtonConfig& data, uint8_t side = 0) { return update_doorbell_button(row, 1, data, side); }
        bool update_doorbell_button(uint8_t row, uint8_t col, const DoorbellButtonConfig& data, uint8_t side = 0);
        void log_doorbell_button(const DoorbellButtonConfig& btn, uint8_t row, uint8_t col);

        size_t get_page_offset(uint8_t page)
        {
            // The pages of some models are not consecutive, the buffer stores them one after another
            const uint8_t side = getPageSide(this->model_data_, page);
            if (side == 0)
            {
                return 0;
            }

            return this->model_data_.memory_size + (side - 1) * this->model_data_.memory_size_side;
        }

        void update_entity_limits();

        // Preferences
        void save_preferences();

        ESPPreferenceObject &get_pref()
        {
            return this->pref_;
        }

        // Automation Callbacks
        #ifdef USE_READ_MEMORY_COMPLETE_CALLBACK
        template<typename F> void add_read_memory_complete_callback(F &&callback)
        {
            this->read_memory_complete_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_READ_MEMORY_FAILED_CALLBACK
        template<typename F> void add_read_memory_failed_callback(F &&callback)
        {
            this->read_memory_failed_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_IDENTIFY_COMPLETE_CALLBACK
        template<typename F> void add_identify_complete_callback(F &&callback)
        {
            this->identify_complete_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_IDENTIFY_CALLBACK
        template<typename F> void add_identify_callback(F &&callback)
        {
            this->identify_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_IDENTIFY_UNKNOWN_CALLBACK
        template<typename F> void add_identify_unknown_callback(F &&callback)
        {
            this->identify_unknown_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_IDENTIFY_FAILED_CALLBACK
        template<typename F> void add_identify_failed_callback(F &&callback)
        {
            this->identify_failed_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_INCOMING_CALL_CALLBACK
        template<typename F> void add_incoming_call_callback(F &&callback)
        {
            this->incoming_call_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_CALL_STARTED_CALLBACK
        template<typename F> void add_call_started_callback(F &&callback)
        {
            this->call_started_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_CALL_ENDED_CALLBACK
        template<typename F> void add_call_ended_callback(F &&callback)
        {
            this->call_ended_callback_.add(std::forward<F>(callback));
        }
        #endif

        #ifdef USE_CALL_FAILED_CALLBACK
        template<typename F> void add_call_failed_callback(F &&callback)
        {
            this->call_failed_callback_.add(std::forward<F>(callback));
        }
        #endif
        
    protected:
        static constexpr const char *TAG = "tc_bus_device";

        // Telegram binary listeners
        #ifdef USE_BINARY_SENSOR
        std::vector<TCBusDeviceListener *> listeners_{};
        #endif

        // General device data
        Model model_{MODEL_NONE};
        ModelData model_data_;
        uint32_t serial_number_{0};
        uint32_t parallel_serial_number_{1000000};
        // 1000000 = not used
        uint32_t parallel_serial_number_2_{1000000};
        // Serial number the current call of a virtual device was addressed to
        uint32_t call_parallel_serial_number_{0};
        uint8_t address_{1};
        DeviceGroup device_group_{DEVICE_GROUP_INDOOR_STATION_CLASSIC};
        bool virtual_{false};
        bool auto_configuration_{false};

        // Memory cache, 0 = the memory is read with every start
        uint32_t memory_cache_max_age_{0};
        uint32_t memory_cache_timestamp_{0};
        uint32_t memory_cache_read_millis_{0};
        uint32_t memory_cache_next_check_{0};
        bool memory_cache_check_pending_{false};
        bool memory_cache_stamp_pending_{false};

        bool address_lock_{false};
        bool use_long_door_opener_protocol_{false};
        bool auto_answer_call_{false};
        bool calling_requires_door_readiness_{false};
        bool door_opener_requires_door_readiness_{false};
        bool door_opener_requires_active_call_{false};
        bool call_time_unlimited_{false};
        uint8_t address_divider_{0};
        uint8_t door_readiness_duration_{7}; // unlimited (0), 8 (1) / ... / 120 (15)
        uint8_t call_time_duration_{7}; // unlimited (0), 8 (1) / ... / 120 (15)
        uint8_t door_opener_duration_{4}; // 0 - 15s

        // Call handling
        uint32_t call_address_{0};
        CallState call_state_{CallState::IDLE};
        bool call_internal_{false};
        bool call_from_parallel_sn_{false};

        // Door readiness
        bool door_readiness_active_{false};
        uint8_t door_readiness_address_{0};

        // Flow Queue Management
        FlowType current_flow_{FLOW_NONE};

        // Memory reading
        uint32_t reading_memory_timeout_ = 0;
        uint16_t memory_buffer_size_{0};
        uint8_t *memory_buffer_{nullptr};
        uint8_t reading_memory_count_{0};
        uint8_t reading_memory_try_{0};
        uint8_t reading_memory_max_{0};
        uint8_t reading_memory_current_page_{0};
        uint8_t reading_memory_max_page_{0};
        uint8_t reading_memory_update_last_{0}; // Last block of a partial reading

        // Memory write verification
        uint32_t write_verify_timeout_ = 0;
        uint8_t write_verify_backup_[WRITE_VERIFY_MAX_BLOCKS * 4]{};
        uint8_t write_verify_mask_[WRITE_VERIFY_MAX_BLOCKS * 4]{};
        uint8_t write_verify_page_{0};
        uint8_t write_verify_first_{0};
        uint8_t write_verify_count_{0};
        uint8_t write_verify_current_{0};
        uint8_t write_verify_try_{0};
        uint8_t write_verify_dirty_{0};
        uint8_t write_verify_last_page_{0};
        bool write_verify_reset_{true};
        bool write_verify_full_{false};
        bool write_verify_wait_group_{false};
        bool write_verify_wait_ack_{false};
        bool memory_mode_{false};
        bool memory_buffer_ready_{false};

        // Preferences
        ESPPreferenceObject pref_;
        // Separate entry, so the stored settings of older versions stay valid
        ESPPreferenceObject pref_parallel_serial_number_2_;

        // Automation Callbacks
        #ifdef USE_READ_MEMORY_COMPLETE_CALLBACK
        LazyCallbackManager<void()> read_memory_complete_callback_{};
        #endif
        #ifdef USE_READ_MEMORY_FAILED_CALLBACK
        LazyCallbackManager<void()> read_memory_failed_callback_{};
        #endif
        #ifdef USE_IDENTIFY_CALLBACK
        LazyCallbackManager<void()> identify_callback_{};
        #endif
        #ifdef USE_IDENTIFY_COMPLETE_CALLBACK
        LazyCallbackManager<void(ModelData)> identify_complete_callback_{};
        #endif
        #ifdef USE_IDENTIFY_UNKNOWN_CALLBACK
        LazyCallbackManager<void()> identify_unknown_callback_{};
        #endif
        #ifdef USE_IDENTIFY_FAILED_CALLBACK
        LazyCallbackManager<void()> identify_failed_callback_{};
        #endif

        #ifdef USE_INCOMING_CALL_CALLBACK
        LazyCallbackManager<void(TelegramData)> incoming_call_callback_{};
        #endif
        #ifdef USE_CALL_STARTED_CALLBACK
        LazyCallbackManager<void(TelegramData)> call_started_callback_{};
        #endif
        #ifdef USE_CALL_ENDED_CALLBACK
        LazyCallbackManager<void(TelegramData)> call_ended_callback_{};
        #endif
        #ifdef USE_CALL_FAILED_CALLBACK
        LazyCallbackManager<void()> call_failed_callback_{};
        #endif

        // Misc
        std::string internal_id_;
        TCBusComponent *tc_bus_{nullptr};

        HighFrequencyLoopRequester high_freq_;

    private:
        // Flow Queue Management
        void execute_read_memory();
        void execute_read_memory_update(uint8_t index, uint8_t page, uint8_t block_count);
        void execute_identify_device();
        void execute_write_memory_verify(const TCBusDeviceFlowQueueItem &flow);

        // Memory write verification
        TCBusDeviceFlowQueueItem begin_memory_write_(uint8_t page, uint8_t first_byte, uint8_t last_byte);
        bool queue_memory_write_(TCBusDeviceFlowQueueItem &flow);
        void write_verify_select_page_();
        void write_verify_begin_blocks_();
        void write_verify_block_();
        void write_verify_mark_dirty_(const uint8_t *reference);
        void write_verify_finish_(bool verified);

        bool is_parallel_serial_number_(uint32_t serial_number) const
        {
            return serial_number == this->parallel_serial_number_ ||
                   (this->parallel_serial_number_2_ != 0 && this->parallel_serial_number_2_ < 1000000 && serial_number == this->parallel_serial_number_2_);
        }
        bool is_own_serial_number_(uint32_t serial_number) const
        {
            return serial_number == this->serial_number_ || this->is_parallel_serial_number_(serial_number);
        }

        bool load_memory_cache_();
        void save_memory_cache_(bool fresh);
        void invalidate_memory_cache_();
        void check_memory_cache_();
    };

    // Flow Queue
    struct TCBusDeviceFlowQueueItem
    {
        FlowType type;
        TCBusDeviceComponent *component;
        uint8_t index; // Memory address, used for READ_MEMORY_UPDATE and WRITE_MEMORY_VERIFY

        // Used for READ_MEMORY_UPDATE and WRITE_MEMORY_VERIFY
        uint8_t page{0};
        uint8_t block_count{0};

        // Only used for WRITE_MEMORY_VERIFY
        bool reset{true};
        bool full{false}; // Write and verify the complete memory, without backup
        uint8_t backup[WRITE_VERIFY_MAX_BLOCKS * 4]{}; // Content of the blocks before the change
        uint8_t data[WRITE_VERIFY_MAX_BLOCKS * 4]{};   // Content of the blocks with the change
        uint8_t mask[WRITE_VERIFY_MAX_BLOCKS * 4]{};   // Bits which belong to the change
    };

    static bool s_running_flow = false;                                         // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    static uint32_t s_last_flow_completion_time = 0;                            // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
    static FixedQueue<TCBusDeviceFlowQueueItem, FLOW_QUEUE_SIZE> s_flow_queue;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
}