#pragma once
#include "raylib.h"
#include "ui/AppContext.h"
#include "models/Message.h"

class ScreenManager;

class MessageBubble
{
private:
    int chatId;
    int messageId;
    float width;
    float bodyH;
    float bodyW;

    MessageBubble(const MessageBubble& other) = delete;
    MessageBubble& operator=(const MessageBubble& other) = delete;

protected:
    AppContext& app;

    MessageBubble(AppContext& context, int chat, int message);

    Message* findMessage() const;

    virtual float bodyHeight(float maxWidth) const = 0;
    virtual float bodyWidth(float maxWidth) const = 0;
    virtual void drawBody(Rectangle box, bool mine) const = 0;

public:
    virtual ~MessageBubble();

    int getMessageId() const;
    float measure(float areaWidth);
    float getHeight() const;
    Rectangle bodyRect(float top) const;
    virtual bool onPress(ScreenManager& nav);
    void draw(float top, bool showStatus, bool selected) const;
};