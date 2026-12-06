#pragma once

#include "../siedle_in_home_bus_device.h"
#include "esphome/components/lock/lock.h"
#include "esphome/core/automation.h"

namespace esphome::siedle_in_home_bus
{
    // Entrance door as a lock. Unlocking sends the door opener telegram,
    // the lock shows as locked again after auto_lock.
    // It also shows as unlocked when a door opener telegram is received from the bus.
    class DoorLock final : public lock::Lock, public Component, public Parented<SiedleInHomeBusDeviceComponent>
    {
        public:
            void set_auto_lock(uint32_t auto_lock) { this->auto_lock_ = auto_lock; }
            // Address of the outdoor station this lock belongs to
            template<typename T> void set_address(T address) { this->address_ = address; }

            void setup() override
            {
                this->traits.set_assumed_state(true);
                this->publish_state(lock::LOCK_STATE_LOCKED);
                this->parent_->add_door_opened_callback([this](uint8_t address) {
                    if (address == this->address_.value_or(ADDRESS_ANY)) this->show_unlocked_();
                });
            }

            // Automation Callbacks
            template<typename F> void add_before_unlock_callback(F &&callback)
            {
                this->before_unlock_callback_.add(std::forward<F>(callback));
            }

            template<typename F> void add_after_unlock_callback(F &&callback)
            {
                this->after_unlock_callback_.add(std::forward<F>(callback));
            }

            template<typename F> void add_lock_callback(F &&callback)
            {
                this->lock_callback_.add(std::forward<F>(callback));
            }

        protected:
            void control(const lock::LockCall &call) override
            {
                auto state = call.get_state();
                if (!state.has_value()) return;

                if (*state == lock::LOCK_STATE_UNLOCKED)
                {
                    this->before_unlock_callback_.call();

                    if (!this->parent_->open_door(this->address_.value_or(ADDRESS_ANY))) return;

                    this->show_unlocked_();
                    this->after_unlock_callback_.call();
                }
                else if (*state == lock::LOCK_STATE_LOCKED)
                {
                    this->cancel_timeout("auto_lock");
                    this->show_locked_();
                }
            }

            void show_unlocked_()
            {
                this->publish_state(lock::LOCK_STATE_UNLOCKED);
                this->set_timeout("auto_lock", this->auto_lock_, [this]() { this->show_locked_(); });
            }

            void show_locked_()
            {
                this->publish_state(lock::LOCK_STATE_LOCKED);
                this->lock_callback_.call();
            }

            uint32_t auto_lock_{5000};
            TemplatableValue<uint8_t> address_{};

            LazyCallbackManager<void()> before_unlock_callback_{};
            LazyCallbackManager<void()> after_unlock_callback_{};
            LazyCallbackManager<void()> lock_callback_{};
    };

    class BeforeUnlockTrigger : public Trigger<> {
        public:
            explicit BeforeUnlockTrigger(DoorLock *parent) {
                parent->add_before_unlock_callback([this]() { this->trigger(); });
            }
    };

    class AfterUnlockTrigger : public Trigger<> {
        public:
            explicit AfterUnlockTrigger(DoorLock *parent) {
                parent->add_after_unlock_callback([this]() { this->trigger(); });
            }
    };

    class LockTrigger : public Trigger<> {
        public:
            explicit LockTrigger(DoorLock *parent) {
                parent->add_lock_callback([this]() { this->trigger(); });
            }
    };
}
