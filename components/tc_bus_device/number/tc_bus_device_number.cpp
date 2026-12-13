#include "../util.h"
#include "tc_bus_device_number.h"

namespace esphome::tc_bus
{
    void SerialNumberNumber::control(float value)
    {
        this->parent_->set_serial_number(value, true);
    }

    void ParallelSerialNumberNumber::control(float value)
    {
        // entity state is updated in update_setting() after validation
        this->parent_->update_setting(SETTING_PARALLEL_SERIAL_NUMBER, value);
    }

    void AddressNumber::control(float value)
    {
        // entity state is updated in update_setting() after validation
        this->parent_->update_setting(SETTING_ADDRESS, value);
    }

    void VolumeHandsetDoorCallNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VOLUME_HANDSET_DOOR_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void VolumeHandsetInternalCallNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VOLUME_HANDSET_INTERNAL_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void VolumeRingtoneNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VOLUME_RINGTONE, value))
        {
            this->publish_state(value);
        }
    }

    void AddressDividerNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_AS_ADDRESS_DIVIDER, value))
        {
            this->publish_state(value);
        }
    }

    void DoorReadinessDurationNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_READINESS_DURATION, value/8))
        {
            this->publish_state(value);
        }
    }

    void CallTimeDurationNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_CALL_TIME_DURATION, value/8))
        {
            this->publish_state(value);
        }
    }

    void DoorOpenerDurationNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_OPENER_DURATION, value))
        {
            this->publish_state(value);
        }
    }

    void VasAddressDividerNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VAS_ADDRESS_DIVIDER, value))
        {
            this->publish_state(value);
        }
    }

    void VideoBrightnessNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_BRIGHTNESS, value))
        {
            this->publish_state(value);
        }
    }

    void VideoContrastNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_CONTRAST, value))
        {
            this->publish_state(value);
        }
    }

    void VideoHueNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_HUE, value))
        {
            this->publish_state(value);
        }
    }

    void VideoDurationNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_DURATION, value))
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonSerialNumberNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_SERIAL_NUMBER, value))
        {
            this->publish_state(value);
        }
    }

    void ParallelSerialNumber2Number::control(float value)
    {
        // A virtual device validates the value and updates the entity state in update_setting()
        if (this->parent_->update_setting(SETTING_PARALLEL_SERIAL_NUMBER_2, value) && !this->parent_->is_virtual())
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonLedSerialNumberNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_LED_SERIAL_NUMBER, value))
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonLedControlFunction1Number::control(float value)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_1, value))
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonLedControlFunction2Number::control(float value)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_LED_CONTROL_FUNCTION_2, value))
        {
            this->publish_state(value);
        }
    }

    void RingDurationNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_RING_DURATION, value))
        {
            this->publish_state(value);
        }
    }

    void VolumeSpeechNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VOLUME_SPEECH, value))
        {
            this->publish_state(value);
        }
    }

    void VolumeAcknowledgeToneNumber::control(float value)
    {
        if (this->parent_->update_setting(SETTING_VOLUME_ACKNOWLEDGE_TONE, value))
        {
            this->publish_state(value);
        }
    }

}