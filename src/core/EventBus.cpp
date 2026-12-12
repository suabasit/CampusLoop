#include "core/EventBus.h"

EventBus::EventBus()
{
}

void EventBus::subscribe(EventListener* listener)
{
    if (listener == nullptr)
    {
        return;
    }
    if (!listeners.contains(listener))
    {
        listeners.add(listener);
    }
}

void EventBus::unsubscribe(EventListener* listener)
{
    listeners.removeItem(listener);
}

void EventBus::publish(const Event& event) const
{
    for (int i = 0; i < listeners.count(); i++)
    {
        listeners[i]->onEvent(event);
    }
}