#include "ui/bubbles/StoryReplyBubble.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/StoryScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/List.h"
#include "models/StoryReplyMessage.h"

namespace
{
    const float labelSpace = 26.0f;
    const float thumbWidth = 90.0f;
    const float thumbHeight = 120.0f;

    float sideFor(float maxWidth)
    {
        if (maxWidth < 230.0f)
        {
            return maxWidth;
        }
        return 230.0f;
    }
}

StoryReplyBubble::StoryReplyBubble(AppContext& context, int chat, int message)
    : MessageBubble(context, chat, message)
{
}

Story* StoryReplyBubble::repliedStory() const
{
    StoryReplyMessage* message = static_cast<StoryReplyMessage*>(findMessage());
    if (message == nullptr)
    {
        return nullptr;
    }
    Story* story = app.stories.findById(message->getStoryId());
    if (story == nullptr || !app.rules.canSeeStory(app.currentId(), *story))
    {
        return nullptr;
    }
    return story;
}

std::string StoryReplyBubble::replyText() const
{
    StoryReplyMessage* message = static_cast<StoryReplyMessage*>(findMessage());
    if (message == nullptr)
    {
        return "";
    }
    return message->getText();
}

float StoryReplyBubble::bodyWidth(float maxWidth) const
{
    return sideFor(maxWidth);
}

float StoryReplyBubble::bodyHeight(float maxWidth) const
{
    float side = sideFor(maxWidth);
    List<std::string> lines;
    Painter::wrap(replyText(), side - 24.0f, 17.0f, lines);
    float pictureSpace = 22.0f;
    if (repliedStory() != nullptr)
    {
        pictureSpace = thumbHeight + 8.0f;
    }
    return labelSpace + pictureSpace + lines.count() * 20.0f + 12.0f;
}

void StoryReplyBubble::drawBody(Rectangle box, bool mine) const
{
    Theme& theme = Theme::get();
    Color ink = theme.text;
    Color soft = theme.subtext;
    if (mine)
    {
        Painter::roundRect(box, 16.0f, theme.accent);
        ink = WHITE;
        soft = Fade(WHITE, 0.8f);
    }
    else
    {
        Painter::roundOutline(box, 16.0f, theme.border, theme.surface, 1.0f);
    }

    std::string label = "Replied to your story";
    if (mine)
    {
        label = "You replied to their story";
    }
    Painter::icon("story", Rectangle{ box.x + 10.0f, box.y + 7.0f, 14.0f, 14.0f }, soft);
    Painter::text(label, box.x + 28.0f, box.y + 8.0f, 12.0f, soft);

    float textTop = box.y + labelSpace;
    Story* story = repliedStory();
    if (story != nullptr)
    {
        Rectangle thumb = Rectangle{ box.x + 12.0f, box.y + labelSpace, thumbWidth, thumbHeight };
        Texture2D texture = Texture2D{};
        if (app.images.getTexture(story->getImageName(), texture) && texture.width > 0 && texture.height > 0)
        {
            float wanted = thumbWidth / thumbHeight;
            float sourceWidth = static_cast<float>(texture.width);
            float sourceHeight = sourceWidth / wanted;
            if (sourceHeight > texture.height)
            {
                sourceHeight = static_cast<float>(texture.height);
                sourceWidth = sourceHeight * wanted;
            }
            Rectangle source = Rectangle{ (texture.width - sourceWidth) / 2.0f, (texture.height - sourceHeight) / 2.0f, sourceWidth, sourceHeight };
            DrawTexturePro(texture, source, thumb, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawRectangleRec(thumb, theme.border);
        }
        if (!story->isActive())
        {
            DrawRectangleRec(thumb, Fade(BLACK, 0.45f));
            Painter::textCentered("Expired", thumb, 13.0f, WHITE);
        }
        textTop = thumb.y + thumbHeight + 8.0f;
    }
    else
    {
        Painter::text("Story unavailable", box.x + 12.0f, textTop, 13.0f, soft);
        textTop = textTop + 22.0f;
    }

    List<std::string> lines;
    Painter::wrap(replyText(), box.width - 24.0f + 1.0f, 17.0f, lines);
    for (int i = 0; i < lines.count(); i++)
    {
        Painter::text(lines[i], box.x + 12.0f, textTop + i * 20.0f, 17.0f, ink);
    }
}

bool StoryReplyBubble::onPress(ScreenManager& nav)
{
    if (findMessage() == nullptr)
    {
        return false;
    }
    Story* story = repliedStory();
    if (story == nullptr)
    {
        nav.say("This story is no longer available");
        return true;
    }
    if (!story->isActive())
    {
        nav.say("This story has expired");
        return true;
    }
    List<int> owner;
    owner.add(story->getAuthorId());
    nav.push(new StoryScreen(app, owner, 0));
    return true;
}
