#pragma once
#include "core/EventListener.h"
#include "core/EventBus.h"

class ReminderListener : public EventListener
{
private:
    EventBus& bus;
    bool flagged;

    ReminderListener(const ReminderListener& other) = delete;
    ReminderListener& operator=(const ReminderListener& other) = delete;

public:
    explicit ReminderListener(EventBus& eventBus);
    ~ReminderListener();

    void onEvent(const Event& event) override;
    bool takeFlag();
};
