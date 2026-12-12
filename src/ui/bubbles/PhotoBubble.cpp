#include "ui/bubbles/PhotoBubble.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "models/PhotoMessage.h"

namespace
{
    float sideFor(float maxWidth)
    {
        if (maxWidth < 240.0f)
        {
            return maxWidth;
        }
        return 240.0f;
    }
}

PhotoBubble::PhotoBubble(AppContext& context, int chat, int message)
    : MessageBubble(context, chat, message)
{
}

float PhotoBubble::bodyWidth(float maxWidth) const
{
    return sideFor(maxWidth);
}

float PhotoBubble::bodyHeight(float maxWidth) const
{
    return sideFor(maxWidth);
}

void PhotoBubble::drawBody(Rectangle box, bool mine) const
{
    PhotoMessage* message = static_cast<PhotoMessage*>(findMessage());
    if (message == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    Texture2D texture = Texture2D{};
    if (app.images.getTexture(message->getImageName(), texture))
    {
        float edge = static_cast<float>(texture.width);
        if (texture.height < texture.width)
        {
            edge = static_cast<float>(texture.height);
        }
        Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
        DrawTexturePro(texture, source, box, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    }
    else
    {
        DrawRectangleRec(box, theme.border);
        Painter::textCentered("Picture not found", box, 14.0f, theme.subtext);
    }
    DrawRectangleLinesEx(box, 1.0f, theme.border);
}