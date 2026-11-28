#ifndef HAL_TIMER_SERVICE_GENERIC_HPP
#define HAL_TIMER_SERVICE_GENERIC_HPP

#include "infra/timer/TimerService.hpp"
#include "infra/util/IntrusiveForwardList.hpp"
#include <condition_variable>
#include <mutex>
#include <thread>

namespace hal
{
    class TimerServiceGeneric
        : public infra::TimerService
        , public infra::IntrusiveForwardList<TimerServiceGeneric>::NodeType
    {
    public:
        explicit TimerServiceGeneric(uint32_t id = infra::systemTimerServiceId);
        TimerServiceGeneric(const TimerServiceGeneric& other) = delete;
        ~TimerServiceGeneric();
        TimerServiceGeneric& operator=(const TimerServiceGeneric& other) = delete;

        void NextTriggerChanged() override;
        infra::TimePoint Now() const override;
        infra::Duration Resolution() const override;

    private:
        static infra::IntrusiveForwardList<TimerServiceGeneric>& LiveServices();
        static std::recursive_mutex& LiveServicesMutex();
        static void TriggerIfLive(const TimerServiceGeneric* service);

        void WaitForTrigger();
        void Trigger();

    private:
        std::condition_variable_any condition;
        std::recursive_mutex mutex;
        infra::TimePoint nextTrigger;
        bool quit = false;
        bool triggering = false;
        std::thread triggerThread;
    };
}

#endif
