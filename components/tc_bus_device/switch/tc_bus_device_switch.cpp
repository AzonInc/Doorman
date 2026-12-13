#include "tc_bus_device_switch.h"
#include "../util.h"
namespace esphome::tc_bus
{
    void UseLongDoorOpenerProtocolSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_USE_LONG_DOOR_OPENER_PROTOCOL, value))
        {
            this->publish_state(value);
        }
    }

    void RingtoneMuteSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_RINGTONE_MUTE, value))
        {
            this->publish_state(value);
        }
    }

    void AutoAnswerCallSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_AUTO_ANSWER_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void CallingRequiresDoorReadinessSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_CALLING_REQUIRES_DOOR_READINESS, value))
        {
            this->publish_state(value);
        }
    }

    void DoorOpenerRequiresActiveCallSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_OPENER_REQUIRES_ACTIVE_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void DoorOpenerRequiresDoorReadinessSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_OPENER_REQUIRES_DOOR_READINESS, value))
        {
            this->publish_state(value);
        }
    }

    void AddressLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_ADDRESS_LOCK, value))
        {
            this->publish_state(value);
        }
    }

    void CallTimeUnlimitedSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_CALL_TIME_UNLIMITED, value))
        {
            this->publish_state(value);
        }
    }

    void RingtoneSelectionLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_RINGTONE_SELECTION_LOCK, value))
        {
            this->publish_state(value);
        }
    }

    void RingtoneMuteButtonLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_RINGTONE_MUTE_BUTTON_LOCK, value))
        {
            this->publish_state(value);
        }
    }

    void AmbientLightInStandbySwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_AMBIENT_LIGHT_IN_STANDBY, value))
        {
            this->publish_state(value);
        }
    }

    void AmbientLightManualLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_AMBIENT_LIGHT_MANUAL_LOCK, value))
        {
            this->publish_state(value);
        }
    }

    void AmbientLightOnCallSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_AMBIENT_LIGHT_ON_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void SeparateCallVolumesSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_SEPARATE_CALL_VOLUMES, value))
        {
            this->publish_state(value);
        }
    }

    void DoorOpenerAutomaticDelaySwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_OPENER_AUTOMATIC_DELAY, value))
        {
            this->publish_state(value);
        }
    }

    void FloorDoorOpenerSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_FLOOR_DOOR_OPENER, value))
        {
            this->publish_state(value);
        }
    }

    void PushToTalkSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_PUSH_TO_TALK, value))
        {
            this->publish_state(value);
        }
    }

    void VideoPrivacyLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_PRIVACY_LOCK, value))
        {
            this->publish_state(value);
        }
    }

    void FunctionButtonLedSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_FUNCTION_BUTTON_LED, value))
        {
            this->publish_state(value);
        }
    }

    void VideoOnParallelCallSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_VIDEO_ON_PARALLEL_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void DoorOpenerLedBlinkInCallSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_DOOR_OPENER_LED_BLINK_IN_CALL, value))
        {
            this->publish_state(value);
        }
    }

    void FloorVideoSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_FLOOR_VIDEO, value))
        {
            this->publish_state(value);
        }
    }

    void LightFunctionSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_LIGHT_FUNCTION, value))
        {
            this->publish_state(value);
        }
    }

    void ProgrammingLockSwitch::write_state(bool value)
    {
        if (this->parent_->update_setting(SETTING_PROGRAMMING_LOCK, value))
        {
            this->publish_state(value);
        }
    }
}