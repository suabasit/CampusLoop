#pragma once
#include "core/List.h"
#include "core/Event.h"
#include "core/EventListener.h"

class EventBus
{
private:
    List<EventListener*> listeners;

    EventBus(const EventBus& other) = delete;
    EventBus& operator=(const EventBus& other) = delete;

public:
    EventBus();

    void subscribe(EventListener* listener);
    void unsubscribe(EventListener* listener);
    void publish(const Event& event) const;
};