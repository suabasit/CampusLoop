#include "services/UsageClock.h"
#include "raylib.h"

UsageClock::UsageClock(EventBus& eventBus)
    : bus(eventBus), startedAt(0.0), limitSeconds(0)
{
}

void UsageClock::setLimit(int seconds)
{
    if (seconds < 0)
    {
        seconds = 0;
    }
    limitSeconds = seconds;
    restart();
}

int UsageClock::getLimit() const
{
    return limitSeconds;
}

void UsageClock::restart()
{
    startedAt = GetTime();
}

void UsageClock::tick()
{
    if (limitSeconds <= 0)
    {
        return;
    }
    if (GetTime() - startedAt >= limitSeconds)
    {
        restart();
        bus.publish(Event(EventUsageReminder, 0, 0, 0, ""));
    }
}
