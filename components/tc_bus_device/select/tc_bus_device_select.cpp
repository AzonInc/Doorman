#include "../util.h"
#include "tc_bus_device_select.h"

namespace esphome::tc_bus
{
    void ModelSelect::control(const std::string &value)
    {
        Model model = string_to_model(value.c_str());
        this->parent_->set_model(model);
    }

    void RingtoneEntranceDoorCallSelect::control(const std::string &value)
    {
        uint8_t ringtone = ringtone_to_int(value.c_str());
        if (this->parent_->update_setting(SETTING_RINGTONE_ENTRANCE_DOOR_CALL, ringtone))
        {
            this->publish_state(value);
        }
    }

    void RingtoneSecondEntranceDoorCallSelect::control(const std::string &value)
    {
        uint32_t ringtone = ringtone_to_int(value.c_str());
        if (value == RINGTONE_SAME_AS_FIRST_NAME)
        {
            ringtone = RINGTONE_SAME_AS_FIRST;
        }

        if (this->parent_->update_setting(SETTING_RINGTONE_SECOND_ENTRANCE_DOOR_CALL, ringtone))
        {
            this->publish_state(value);
        }
    }

    void RingtoneFloorCallSelect::control(const std::string &value)
    {
        uint8_t ringtone = ringtone_to_int(value.c_str());
        if (this->parent_->update_setting(SETTING_RINGTONE_FLOOR_CALL, ringtone))
        {
            this->publish_state(value);
        }
    }

    void RingtoneInternalCallSelect::control(const std::string &value)
    {
        uint8_t ringtone = ringtone_to_int(value.c_str());
        if (this->parent_->update_setting(SETTING_RINGTONE_INTERNAL_CALL, ringtone))
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonActionSelect::control(size_t index)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_ACTION, index))
        {
            this->publish_state(index);
        }
    }

    void LightButtonActionSelect::control(size_t index)
    {
        if (this->parent_->update_setting(SETTING_LIGHT_BUTTON_ACTION, index))
        {
            this->publish_state(index);
        }
    }

    void AcknowledgeToneSelect::control(size_t index)
    {
        if (this->parent_->update_setting(SETTING_ACKNOWLEDGE_TONE, index))
        {
            this->publish_state(index);
        }
    }

}