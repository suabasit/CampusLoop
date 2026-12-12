#include "ui/ReminderListener.h"

ReminderListener::ReminderListener(EventBus& eventBus)
    : bus(eventBus), flagged(false)
{
    bus.subscribe(this);
}

ReminderListener::~ReminderListener()
{
    bus.unsubscribe(this);
}

void ReminderListener::onEvent(const Event& event)
{
    if (event.getKind() == EventUsageReminder)
    {
        flagged = true;
    }
}

bool ReminderListener::takeFlag()
{
    bool result = flagged;
    flagged = false;
    return result;
}
