#include "ui/screens/NotificationScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

namespace
{
    const float stripHeight = 48.0f;
    const float rowHeight = 72.0f;
    const int askClear = 1;
}

NotificationScreen::NotificationScreen(AppContext& context)
    : Screen(context, "Notifications"), markAllButton("Mark all", ButtonPlain), clearButton("Clear", ButtonPlain), knownTotal(-1)
{
}

bool NotificationScreen::usesTopBar() const
{
    return false;
}

void NotificationScreen::onShow()
{
    rebuild();
}

void NotificationScreen::onResize()
{
    clearButton.setBounds(Rectangle{ area.width - 12.0f - 64.0f, area.y + 6.0f, 64.0f, 36.0f });
    markAllButton.setBounds(Rectangle{ area.width - 12.0f - 64.0f - 4.0f - 100.0f, area.y + 6.0f, 100.0f, 36.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight });
}

void NotificationScreen::rebuild()
{
    ids.clear();
    int me = app.currentId();
    List<Notification*> mine;
    app.notes.collectFor(me, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        if (!app.rules.canSeePerson(me, mine[i]->getActorId()))
        {
            continue;
        }
        ids.add(mine[i]->getId());
    }
    knownTotal = app.notes.count();
}

void NotificationScreen::open(int notificationId)
{
    Notification* item = app.notes.findById(notificationId);
    if (item == nullptr)
    {
        return;
    }
    int me = app.currentId();
    NotificationTarget kind = item->getTargetKind();
    int target = item->getTargetId();
    int actor = item->getActorId();

    app.actions.markNotificationRead(me, notificationId);

    if (kind == TargetPost)
    {
        if (app.posts.findById(target) == nullptr)
        {
            navigator().say("That post no longer exists");
            return;
        }
        Links::openPost(app, navigator(), target);
    }
    else if (kind == TargetProfile)
    {
        Links::openProfile(app, navigator(), actor);
    }
    else if (kind == TargetChat)
    {
        Links::openChat(app, navigator(), actor);
    }
}

void NotificationScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY();
    for (int i = 0; i < ids.count(); i++)
    {
        Rectangle row = Rectangle{ 0.0f, y, area.width, rowHeight };
        if (Viewport::over(row))
        {
            open(ids[i]);
            return;
        }
        y = y + rowHeight;
    }
}

void NotificationScreen::updateContent()
{
    int me = app.currentId();
    int answer = navigator().takeAnswer(askClear);
    if (answer == 1)
    {
        app.actions.clearNotifications(me);
    }
    if (app.notes.count() != knownTotal)
    {
        rebuild();
    }

    Theme& theme = Theme::get();
    markAllButton.setTint(theme.accent);
    clearButton.setTint(theme.danger);
    markAllButton.update();
    clearButton.update();

    if (markAllButton.wasClicked())
    {
        app.actions.markAllNotificationsRead(me);
    }
    if (clearButton.wasClicked())
    {
        if (ids.isEmpty())
        {
            navigator().say("Nothing to clear");
        }
        else
        {
            navigator().ask("Clear notifications", "Remove all of your notifications?", askClear, "Clear", "Cancel");
        }
    }

    scroll.setContentHeight(ids.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void NotificationScreen::drawRow(const Notification& item, float y) const
{
    Theme& theme = Theme::get();
    int width = static_cast<int>(area.width);

    DrawRectangle(0, static_cast<int>(y), width, static_cast<int>(rowHeight), theme.surface);
    if (!item.isRead())
    {
        DrawRectangle(0, static_cast<int>(y), width, static_cast<int>(rowHeight), Fade(theme.accent, 0.08f));
    }
    DrawRectangle(0, static_cast<int>(y + rowHeight) - 1, width, 1, theme.border);

    std::string iconName = item.getIconName();
    Color tint = theme.accent;
    bool heart = iconName == "heart";
    if (heart)
    {
        tint = theme.like;
    }
    Vector2 center = Vector2{ 36.0f, y + rowHeight / 2.0f };
    DrawCircleV(center, 22.0f, Fade(tint, 0.15f));
    Painter::icon(iconName, Rectangle{ center.x - 11.0f, center.y - 11.0f, 22.0f, 22.0f }, tint, heart);

    Account* actor = app.users.findById(item.getActorId());
    std::string name = "Deleted user";
    if (actor != nullptr)
    {
        name = actor->getDisplayName();
    }

    float textWidth = area.width - 72.0f - 40.0f;
    List<std::string> lines;
    Painter::wrap(item.describe(name), textWidth, 15.0f, lines);
    int shown = lines.count();
    if (shown > 2)
    {
        shown = 2;
    }
    float textTop = y + 12.0f;
    for (int i = 0; i < shown; i++)
    {
        std::string line = lines[i];
        if (i == 1 && lines.count() > 2)
        {
            line = Painter::fitted(line + "...", 15.0f, textWidth);
        }
        Painter::text(line, 72.0f, textTop + i * 19.0f, 15.0f, theme.text);
    }
    Painter::text(item.getCreatedAt().toLabel(), 72.0f, textTop + shown * 19.0f + 2.0f, 13.0f, theme.subtext);

    if (!item.isRead())
    {
        DrawCircleV(Vector2{ area.width - 22.0f, y + rowHeight / 2.0f }, 5.0f, theme.accent);
    }
}

void NotificationScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    Painter::text("Notifications", 16.0f, area.y + 13.0f, 20.0f, theme.text);
    markAllButton.draw();
    clearButton.draw();

    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    float y = view.y - scroll.scrollY();
    for (int i = 0; i < ids.count(); i++)
    {
        if (y + rowHeight >= view.y && y <= view.y + view.height)
        {
            Notification* item = app.notes.findById(ids[i]);
            if (item != nullptr)
            {
                drawRow(*item, y);
            }
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (ids.isEmpty())
    {
        Painter::textCentered("No notifications yet", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Likes, comments and follows show up here", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}