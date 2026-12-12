#pragma once
#include "models/Notification.h"
#include "core/Event.h"

class NotificationFactory
{
public:
    static Notification* createEmpty(unsigned char typeTag);
    static Notification* fromEvent(const Event& event);
};