#include "ui/bubbles/TextBubble.h"
#include "ui/TextLayout.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "models/TextMessage.h"

namespace
{
    const float textSize = 17.0f;
    const float lineGap = 3.0f;
}

TextBubble::TextBubble(AppContext& context, int chat, int message)
    : MessageBubble(context, chat, message)
{
}

float TextBubble::bodyWidth(float maxWidth) const
{
    TextMessage* message = static_cast<TextMessage*>(findMessage());
    if (message == nullptr)
    {
        return 0.0f;
    }
    TextLayout layout;
    layout.build(message->getText(), maxWidth - 24.0f, textSize, lineGap);
    return layout.widest() + 24.0f;
}

float TextBubble::bodyHeight(float maxWidth) const
{
    TextMessage* message = static_cast<TextMessage*>(findMessage());
    if (message == nullptr)
    {
        return 0.0f;
    }
    TextLayout layout;
    layout.build(message->getText(), maxWidth - 24.0f, textSize, lineGap);
    return layout.height() + 12.0f;
}

void TextBubble::drawBody(Rectangle box, bool mine) const
{
    TextMessage* message = static_cast<TextMessage*>(findMessage());
    if (message == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    Color ink = theme.text;
    Color linkInk = theme.accent;
    if (mine)
    {
        Painter::roundRect(box, 16.0f, theme.accent);
        ink = WHITE;
        linkInk = Color{ 255, 236, 170, 255 };
    }
    else
    {
        Painter::roundOutline(box, 16.0f, theme.border, theme.surface, 1.0f);
    }

    TextLayout layout;
    layout.build(message->getText(), box.width - 24.0f + 1.0f, textSize, lineGap);
    layout.draw(box.x + 12.0f, box.y + 6.0f, ink, linkInk);
}
