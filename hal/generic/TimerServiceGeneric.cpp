#include "hal/generic/TimerServiceGeneric.hpp"
#include "infra/event/EventDispatcher.hpp"
#include "infra/util/ReallyAssert.hpp"

namespace hal
{
    TimerServiceGeneric::TimerServiceGeneric(uint32_t id)
        : infra::TimerService(id)
        , nextTrigger(NextTrigger())
    {
        {
            std::scoped_lock lock{ LiveServicesMutex() };
            LiveServices().push_front(*this);
        }

        triggerThread = std::thread([this]()
            {
                WaitForTrigger();
            });
    }

    TimerServiceGeneric::~TimerServiceGeneric()
    {
        {
            // The lock is recursive: in a timer callback of this service it is already held, and triggering is set
            std::scoped_lock lock{ LiveServicesMutex() };
            really_assert(!triggering);
            LiveServices().erase_slow(*this);
        }

        {
            // Under the lock, the trigger thread cannot test quit and miss the notify before it waits
            std::scoped_lock lock{ mutex };
            quit = true;
            condition.notify_one();
        }

        triggerThread.join();
    }

    void TimerServiceGeneric::NextTriggerChanged()
    {
        std::unique_lock<std::recursive_mutex> lock(mutex);
        nextTrigger = NextTrigger();
        condition.notify_one();
    }

    infra::TimePoint TimerServiceGeneric::Now() const
    {
        return std::chrono::system_clock::now();
    }

    infra::Duration TimerServiceGeneric::Resolution() const
    {
        return std::chrono::duration<long long, std::chrono::system_clock::period>(1);
    }

    infra::IntrusiveForwardList<TimerServiceGeneric>& TimerServiceGeneric::LiveServices()
    {
        static infra::IntrusiveForwardList<TimerServiceGeneric> liveServices;
        return liveServices;
    }

    std::recursive_mutex& TimerServiceGeneric::LiveServicesMutex()
    {
        static std::recursive_mutex liveServicesMutex;
        return liveServicesMutex;
    }

    void TimerServiceGeneric::TriggerIfLive(const TimerServiceGeneric* service)
    {
        std::scoped_lock lock{ LiveServicesMutex() };

        // Compare addresses only: the service may be destroyed, so it is never dereferenced before it is found
        for (auto& live : LiveServices())
            if (&live == service)
            {
                live.triggering = true;
                live.Trigger();
                live.triggering = false;
                return;
            }
    }

    void TimerServiceGeneric::Trigger()
    {
        std::unique_lock<std::recursive_mutex> eventLock(mutex);
        Progressed(Now());
        NextTriggerChanged();
    }

    void TimerServiceGeneric::WaitForTrigger()
    {
        std::unique_lock<std::recursive_mutex> lock(mutex);

        while (!quit)
        {
            if (nextTrigger != infra::TimePoint::max())
                condition.wait_until(lock, nextTrigger);
            else
                condition.wait(lock);

            if (!quit && nextTrigger != infra::TimePoint::max() && nextTrigger <= Now())
            {
                nextTrigger = infra::TimePoint::max();

                // The action can outlive the service: reach it only through the live-service list
                infra::EventDispatcher::Instance().Schedule([service = this]()
                    {
                        TriggerIfLive(service);
                    });
            }
        }
    }
}
