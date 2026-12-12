#pragma once
#include "core/EventListener.h"

class ActivityLogger : public EventListener
{
public:
    void onEvent(const Event& event) override;
};