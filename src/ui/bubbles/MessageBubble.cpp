#include "ui/bubbles/MessageBubble.h"
#include "ui/Painter.h"
#include "core/Theme.h"

namespace
{
    const float sidePad = 12.0f;
    const float timeLine = 18.0f;
    const float gap = 6.0f;
}

MessageBubble::MessageBubble(AppContext& context, int chat, int message)
    : chatId(chat), messageId(message), width(0.0f), bodyH(0.0f), bodyW(0.0f), app(context)
{
}

MessageBubble::~MessageBubble()
{
}

Message* MessageBubble::findMessage() const
{
    Chat* chat = app.chats.findById(chatId);
    if (chat == nullptr)
    {
        return nullptr;
    }
    return chat->findMessage(messageId);
}

float MessageBubble::measure(float areaWidth)
{
    width = areaWidth;
    float maxWidth = areaWidth * 0.72f;
    bodyW = bodyWidth(maxWidth);
    bodyH = bodyHeight(maxWidth);
    return bodyH + timeLine + gap;
}

int MessageBubble::getMessageId() const
{
    return messageId;
}

bool MessageBubble::onPress(ScreenManager& nav)
{
    return false;
}

Rectangle MessageBubble::bodyRect(float top) const
{
    Message* message = findMessage();
    float x = sidePad;
    if (message != nullptr && message->getSenderId() == app.currentId())
    {
        x = width - sidePad - bodyW;
    }
    return Rectangle{ x, top, bodyW, bodyH };
}

float MessageBubble::getHeight() const
{
    return bodyH + timeLine + gap;
}

void MessageBubble::draw(float top, bool showStatus, bool selected) const
{
    Message* message = findMessage();
    if (message == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    bool mine = message->getSenderId() == app.currentId();

    Rectangle body = bodyRect(top);
    float x = body.x;
    if (selected)
    {
        Rectangle ring = Rectangle{ body.x - 4.0f, body.y - 4.0f, body.width + 8.0f, body.height + 8.0f };
        Painter::roundRect(ring, 18.0f, Fade(theme.accent, 0.35f));
    }
    drawBody(body, mine);

    std::string line = message->getCreatedAt().toClockString();
    Color ink = theme.subtext;
    if (mine && showStatus)
    {
        line = line + " - " + message->getStatusName();
        if (message->getStatus() == StatusSeen)
        {
            ink = theme.accent;
        }
    }
    float lineWidth = Painter::width(line, 12.0f);
    float lineX = x;
    if (mine)
    {
        lineX = x + bodyW - lineWidth;
    }
    Painter::text(line, lineX, top + bodyH + 3.0f, 12.0f, ink);

    int hearts = message->reactionCount(ReactionHeart);
    int checks = message->reactionCount(ReactionCheck);
    if (hearts == 0 && checks == 0)
    {
        return;
    }
    float chipX = x + bodyW + 6.0f;
    if (mine)
    {
        chipX = x - 6.0f - 74.0f;
    }
    float chipY = top + bodyH - 22.0f;
    if (hearts > 0)
    {
        Rectangle chip = Rectangle{ chipX, chipY, 36.0f, 22.0f };
        Painter::roundOutline(chip, 11.0f, theme.border, theme.surface, 1.0f);
        Painter::icon("heart", Rectangle{ chip.x + 4.0f, chip.y + 4.0f, 14.0f, 14.0f }, theme.like, true);
        Painter::text(std::to_string(hearts), chip.x + 21.0f, chip.y + 5.0f, 12.0f, theme.text);
        chipX = chipX + 38.0f;
    }
    if (checks > 0)
    {
        Rectangle chip = Rectangle{ chipX, chipY, 36.0f, 22.0f };
        Painter::roundOutline(chip, 11.0f, theme.border, theme.surface, 1.0f);
        Painter::icon("check", Rectangle{ chip.x + 4.0f, chip.y + 4.0f, 14.0f, 14.0f }, theme.accent);
        Painter::text(std::to_string(checks), chip.x + 21.0f, chip.y + 5.0f, 12.0f, theme.text);
    }
}