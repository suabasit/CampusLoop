#pragma once
#include "core/EventBus.h"

class UsageClock
{
private:
    EventBus& bus;
    double startedAt;
    int limitSeconds;

    UsageClock(const UsageClock& other) = delete;
    UsageClock& operator=(const UsageClock& other) = delete;

public:
    explicit UsageClock(EventBus& eventBus);

    void setLimit(int seconds);
    int getLimit() const;
    void restart();
    void tick();
};
