#include "ui/bubbles/SharedPostBubble.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "core/TextParser.h"
#include "core/Theme.h"
#include "models/SharedPostMessage.h"

namespace
{
    const float stripHeight = 58.0f;

    float sideFor(float maxWidth)
    {
        if (maxWidth < 240.0f)
        {
            return maxWidth;
        }
        return 240.0f;
    }
}

SharedPostBubble::SharedPostBubble(AppContext& context, int chat, int message)
    : MessageBubble(context, chat, message)
{
}

Post* SharedPostBubble::sharedPost() const
{
    SharedPostMessage* message = static_cast<SharedPostMessage*>(findMessage());
    if (message == nullptr)
    {
        return nullptr;
    }
    Post* post = app.posts.findById(message->getPostId());
    if (post == nullptr || !app.rules.canSeePost(app.currentId(), *post))
    {
        return nullptr;
    }
    return post;
}

bool SharedPostBubble::hasPicture(std::string& name) const
{
    Post* post = sharedPost();
    if (post == nullptr)
    {
        return false;
    }
    List<std::string> pictures;
    post->collectImages(pictures);
    if (pictures.isEmpty())
    {
        return false;
    }
    name = pictures[0];
    return true;
}

float SharedPostBubble::bodyWidth(float maxWidth) const
{
    return sideFor(maxWidth);
}

float SharedPostBubble::bodyHeight(float maxWidth) const
{
    std::string name;
    if (hasPicture(name))
    {
        return sideFor(maxWidth) + stripHeight;
    }
    return 92.0f;
}

void SharedPostBubble::drawBody(Rectangle box, bool mine) const
{
    Theme& theme = Theme::get();
    Painter::roundOutline(box, 14.0f, theme.border, theme.surface, 1.5f);

    Post* post = sharedPost();
    if (post == nullptr)
    {
        Painter::icon("close", Rectangle{ box.x + 14.0f, box.y + 14.0f, 20.0f, 20.0f }, theme.subtext);
        Painter::text("This post is not available", box.x + 42.0f, box.y + 16.0f, 14.0f, theme.subtext);
        return;
    }

    float textTop = box.y + 10.0f;
    std::string picture;
    if (hasPicture(picture))
    {
        Rectangle image = Rectangle{ box.x + 1.0f, box.y + 1.0f, box.width - 2.0f, box.width - 2.0f };
        Texture2D texture = Texture2D{};
        if (app.images.getTexture(picture, texture))
        {
            float edge = static_cast<float>(texture.width);
            if (texture.height < texture.width)
            {
                edge = static_cast<float>(texture.height);
            }
            Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
            DrawTexturePro(texture, source, image, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawRectangleRec(image, theme.border);
        }
        textTop = box.y + box.width + 8.0f;
    }
    else
    {
        Painter::icon("send", Rectangle{ box.x + 12.0f, box.y + 12.0f, 18.0f, 18.0f }, theme.accent);
        textTop = box.y + 38.0f;
        Painter::text(post->getTypeName() + " post", box.x + 38.0f, box.y + 13.0f, 13.0f, theme.accent);
    }

    Account* author = app.users.findById(post->getAuthorId());
    std::string name = "Deleted user";
    if (author != nullptr)
    {
        name = author->getDisplayName();
    }
    Painter::text(Painter::fitted(name, 14.0f, box.width - 24.0f, true), box.x + 12.0f, textTop, 14.0f, theme.text, true);
    std::string preview = TextParser::withoutMarks(post->getPreview());
    if (preview.empty())
    {
        preview = "Tap to open";
    }
    Painter::text(Painter::fitted(preview, 13.0f, box.width - 24.0f), box.x + 12.0f, textTop + 20.0f, 13.0f, theme.subtext);
}

bool SharedPostBubble::onPress(ScreenManager& nav)
{
    SharedPostMessage* message = static_cast<SharedPostMessage*>(findMessage());
    if (message == nullptr)
    {
        return false;
    }
    if (sharedPost() == nullptr)
    {
        nav.say("This post is not available");
        return true;
    }
    Links::openPost(app, nav, message->getPostId());
    return true;
}
