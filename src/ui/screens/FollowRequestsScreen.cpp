#include "ui/screens/FollowRequestsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float rowHeight = 72.0f;
}

FollowRequestsScreen::FollowRequestsScreen(AppContext& context)
    : Screen(context, "Follow requests")
{
}

void FollowRequestsScreen::onShow()
{
    load();
}

void FollowRequestsScreen::onResize()
{
    scroll.setBounds(area);
}

void FollowRequestsScreen::load()
{
    ids.clear();
    List<int> raw;
    app.users.getPendingRequestsFor(app.currentId(), raw);
    for (int i = 0; i < raw.count(); i++)
    {
        if (app.users.findById(raw[i]) != nullptr)
        {
            ids.add(raw[i]);
        }
    }
    scroll.setContentHeight(ids.count() * rowHeight + 16.0f);
}

void FollowRequestsScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        int id = ids[i];
        Rectangle accept = Rectangle{ area.width - 12.0f - 84.0f - 8.0f - 84.0f, y + 20.0f, 84.0f, 32.0f };
        Rectangle decline = Rectangle{ area.width - 12.0f - 84.0f, y + 20.0f, 84.0f, 32.0f };
        try
        {
            if (Viewport::over(accept))
            {
                app.actions.acceptRequest(app.currentId(), id);
                navigator().say("Request accepted");
                load();
                return;
            }
            if (Viewport::over(decline))
            {
                app.actions.declineRequest(app.currentId(), id);
                load();
                return;
            }
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
            load();
            return;
        }
        if (Viewport::over(Rectangle{ 0.0f, y, accept.x - 4.0f, rowHeight }))
        {
            Links::openProfile(app, navigator(), id);
            return;
        }
        y = y + rowHeight;
    }
}

void FollowRequestsScreen::updateContent()
{
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void FollowRequestsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        Account* person = app.users.findById(ids[i]);
        if (person != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 12.0f, 48.0f, 48.0f });
            face.setSource(person->getAvatarName(), person->getDisplayName());
            face.setMaskColor(theme.background);
            face.draw();
            float room = area.width - 12.0f - 84.0f - 8.0f - 84.0f - 76.0f - 8.0f;
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, room, true), 72.0f, y + 16.0f, 16.0f, theme.text, true);
            Painter::text(Painter::fitted("@" + person->getUsername(), 13.0f, room), 72.0f, y + 38.0f, 13.0f, theme.subtext);

            Rectangle accept = Rectangle{ area.width - 12.0f - 84.0f - 8.0f - 84.0f, y + 20.0f, 84.0f, 32.0f };
            Rectangle decline = Rectangle{ area.width - 12.0f - 84.0f, y + 20.0f, 84.0f, 32.0f };
            Painter::roundRect(accept, 8.0f, theme.accent);
            Painter::textCentered("Accept", accept, 14.0f, WHITE);
            Painter::roundOutline(decline, 8.0f, theme.border, theme.surface, 1.5f);
            Painter::textCentered("Decline", decline, 14.0f, theme.text);
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (ids.isEmpty())
    {
        Painter::textCentered("No pending requests", Rectangle{ 0.0f, view.y + 60.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}