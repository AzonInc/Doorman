#pragma once

#include "esphome/components/switch/switch.h"
#include "../tc_bus_device.h"

namespace esphome::tc_bus
{
    class UseLongDoorOpenerProtocolSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        UseLongDoorOpenerProtocolSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class RingtoneMuteSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        RingtoneMuteSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class AutoAnswerCallSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        AutoAnswerCallSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class CallingRequiresDoorReadinessSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        CallingRequiresDoorReadinessSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class DoorOpenerRequiresActiveCallSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        DoorOpenerRequiresActiveCallSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class DoorOpenerRequiresDoorReadinessSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        DoorOpenerRequiresDoorReadinessSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class AddressLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        AddressLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class CallTimeUnlimitedSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        CallTimeUnlimitedSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class RingtoneSelectionLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        RingtoneSelectionLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class RingtoneMuteButtonLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        RingtoneMuteButtonLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class AmbientLightInStandbySwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        AmbientLightInStandbySwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class AmbientLightManualLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        AmbientLightManualLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class AmbientLightOnCallSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        AmbientLightOnCallSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class SeparateCallVolumesSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        SeparateCallVolumesSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class DoorOpenerAutomaticDelaySwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        DoorOpenerAutomaticDelaySwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class FloorDoorOpenerSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        FloorDoorOpenerSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class PushToTalkSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        PushToTalkSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class VideoPrivacyLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        VideoPrivacyLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class FunctionButtonLedSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        FunctionButtonLedSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class VideoOnParallelCallSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        VideoOnParallelCallSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class DoorOpenerLedBlinkInCallSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        DoorOpenerLedBlinkInCallSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class FloorVideoSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        FloorVideoSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class LightFunctionSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        LightFunctionSwitch() = default;

      protected:
        void write_state(bool value) override;
    };

    class ProgrammingLockSwitch final : public switch_::Switch, public Parented<TCBusDeviceComponent> {
      public:
        ProgrammingLockSwitch() = default;

      protected:
        void write_state(bool value) override;
    };
}