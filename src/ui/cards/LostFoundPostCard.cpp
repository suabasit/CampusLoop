#include "ui/cards/LostFoundPostCard.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "models/LostFoundPost.h"

namespace
{
    Rectangle claimRect(Rectangle area)
    {
        return Rectangle{ 26.0f, area.y + 4.0f + 100.0f, 150.0f, 36.0f };
    }
}

LostFoundPostCard::LostFoundPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

bool LostFoundPostCard::viewerIsPoster() const
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return false;
    }
    return post->getAuthorId() == app.currentId();
}

float LostFoundPostCard::bodyHeight(float width) const
{
    float panel = 100.0f;
    if (viewerIsPoster())
    {
        panel = 148.0f;
    }
    return panel + 8.0f;
}

bool LostFoundPostCard::updateBody(Rectangle area, bool pressed)
{
    LostFoundPost* post = static_cast<LostFoundPost*>(findPost());
    if (post == nullptr)
    {
        return false;
    }
    if (!viewerIsPoster() || !post->isOpen())
    {
        return false;
    }
    Rectangle button = claimRect(area);
    if (!Viewport::over(button))
    {
        return false;
    }
    Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
    if (!pressed)
    {
        return false;
    }
    try
    {
        app.actions.claimItem(app.currentId(), postId);
        nav.say("Marked as claimed");
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
    return true;
}

void LostFoundPostCard::drawBody(Rectangle area) const
{
    LostFoundPost* post = static_cast<LostFoundPost*>(findPost());
    if (post == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    float panelHeight = 100.0f;
    if (viewerIsPoster())
    {
        panelHeight = 148.0f;
    }
    Rectangle panel = Rectangle{ 12.0f, area.y + 4.0f, area.width - 24.0f, panelHeight };
    Painter::roundOutline(panel, 12.0f, theme.border, theme.surface, 1.5f);

    std::string kind = "LOST";
    Color kindColor = theme.danger;
    if (post->isFoundItem())
    {
        kind = "FOUND";
        kindColor = theme.accent;
    }
    float kindWidth = Painter::width(kind, 13.0f) + 20.0f;
    Rectangle chip = Rectangle{ panel.x + 14.0f, panel.y + 12.0f, kindWidth, 24.0f };
    Painter::roundRect(chip, 12.0f, kindColor);
    Painter::textCentered(kind, chip, 13.0f, WHITE);

    std::string status = post->getStatusName();
    Color statusColor = theme.subtext;
    if (post->isOpen())
    {
        statusColor = theme.accent;
    }
    float statusWidth = Painter::width(status, 14.0f);
    Painter::text(status, panel.x + panel.width - statusWidth - 14.0f, panel.y + 16.0f, 14.0f, statusColor);

    Painter::text(Painter::fitted(post->getItem(), 20.0f, panel.width - 28.0f), panel.x + 14.0f, panel.y + 44.0f, 20.0f, theme.text);
    Painter::text(Painter::fitted("Place: " + post->getPlace(), 15.0f, panel.width - 28.0f), panel.x + 14.0f, panel.y + 74.0f, 15.0f, theme.subtext);

    if (viewerIsPoster())
    {
        Rectangle button = claimRect(area);
        if (post->isOpen())
        {
            Painter::roundRect(button, 10.0f, theme.accent);
            Painter::textCentered("Mark claimed", button, 15.0f, WHITE);
        }
        else
        {
            Painter::roundRect(button, 10.0f, theme.border);
            Painter::textCentered("Claimed", button, 15.0f, theme.subtext);
        }
    }
}