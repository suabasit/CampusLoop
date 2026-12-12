#pragma once
#include "ui/bubbles/MessageBubble.h"

class MessageBubbleFactory
{
public:
    static MessageBubble* create(AppContext& app, const Message& message);
};