#pragma once

#include "../siedle_in_home_bus_device.h"
#include "esphome/components/lock/lock.h"

namespace esphome::siedle_in_home_bus
{
    // Entrance door as a lock. Unlocking sends the door opener message,
    // the lock shows as locked again after auto_lock.
    class DoorLock final : public lock::Lock, public Component, public Parented<SiedleInHomeBusDeviceComponent>
    {
        public:
            void set_auto_lock(uint32_t auto_lock) { this->auto_lock_ = auto_lock; }

            void setup() override
            {
                this->traits.set_assumed_state(true);
                this->publish_state(lock::LOCK_STATE_LOCKED);
            }

        protected:
            void control(const lock::LockCall &call) override
            {
                auto state = call.get_state();
                if (!state.has_value()) return;

                if (*state == lock::LOCK_STATE_UNLOCKED)
                {
                    if (!this->parent_->open_door()) return;

                    this->publish_state(lock::LOCK_STATE_UNLOCKED);
                    this->set_timeout("auto_lock", this->auto_lock_, [this]() {
                        this->publish_state(lock::LOCK_STATE_LOCKED);
                    });
                }
                else if (*state == lock::LOCK_STATE_LOCKED)
                {
                    this->cancel_timeout("auto_lock");
                    this->publish_state(lock::LOCK_STATE_LOCKED);
                }
            }

            uint32_t auto_lock_{5000};
    };
}
