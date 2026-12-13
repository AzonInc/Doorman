#pragma once

#include "esphome/components/number/number.h"
#include "../tc_bus_device.h"

namespace esphome::tc_bus
{
    class SerialNumberNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        SerialNumberNumber() = default;

      protected:
        void control(float value) override;
    };

    class ParallelSerialNumberNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        ParallelSerialNumberNumber() = default;

      protected:
        void control(float value) override;
    };

    class AddressNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        AddressNumber() = default;

      protected:
        void control(float value) override;
    };

    class VolumeHandsetDoorCallNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VolumeHandsetDoorCallNumber() = default;
    
      protected:
        void control(float value) override;
    };

    class VolumeHandsetInternalCallNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VolumeHandsetInternalCallNumber() = default;
      
      protected:
        void control(float value) override;
    };

    class VolumeRingtoneNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VolumeRingtoneNumber() = default;
      
      protected:
        void control(float value) override;
    };

    class AddressDividerNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        AddressDividerNumber() = default;

      protected:
        void control(float value) override;
    };

    class DoorReadinessDurationNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        DoorReadinessDurationNumber() = default;

      protected:
        void control(float value) override;
    };

    class CallTimeDurationNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        CallTimeDurationNumber() = default;

      protected:
        void control(float value) override;
    };

    class DoorOpenerDurationNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        DoorOpenerDurationNumber() = default;

      protected:
        void control(float value) override;
    };

    class VasAddressDividerNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VasAddressDividerNumber() = default;

      protected:
        void control(float value) override;
    };

    class VideoBrightnessNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VideoBrightnessNumber() = default;

      protected:
        void control(float value) override;
    };

    class VideoContrastNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VideoContrastNumber() = default;

      protected:
        void control(float value) override;
    };

    class VideoHueNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VideoHueNumber() = default;

      protected:
        void control(float value) override;
    };

    class VideoDurationNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VideoDurationNumber() = default;

      protected:
        void control(float value) override;
    };

    class FunctionButtonSerialNumberNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        FunctionButtonSerialNumberNumber() = default;

      protected:
        void control(float value) override;
    };

    class ParallelSerialNumber2Number final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        ParallelSerialNumber2Number() = default;

      protected:
        void control(float value) override;
    };

    class FunctionButtonLedSerialNumberNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        FunctionButtonLedSerialNumberNumber() = default;

      protected:
        void control(float value) override;
    };

    class FunctionButtonLedControlFunction1Number final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        FunctionButtonLedControlFunction1Number() = default;

      protected:
        void control(float value) override;
    };

    class FunctionButtonLedControlFunction2Number final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        FunctionButtonLedControlFunction2Number() = default;

      protected:
        void control(float value) override;
    };

    class RingDurationNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        RingDurationNumber() = default;

      protected:
        void control(float value) override;
    };

    class VolumeSpeechNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VolumeSpeechNumber() = default;

      protected:
        void control(float value) override;
    };

    class VolumeAcknowledgeToneNumber final : public number::Number, public Parented<TCBusDeviceComponent> {
      public:
        VolumeAcknowledgeToneNumber() = default;

      protected:
        void control(float value) override;
    };

}