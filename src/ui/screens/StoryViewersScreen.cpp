#include "ui/screens/StoryViewersScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

namespace
{
    const float rowHeight = 64.0f;
}

StoryViewersScreen::StoryViewersScreen(AppContext& context, int story)
    : Screen(context, "Viewers"), storyId(story)
{
}

void StoryViewersScreen::onShow()
{
    load();
}

void StoryViewersScreen::onResize()
{
    scroll.setBounds(area);
}

void StoryViewersScreen::load()
{
    viewerIds.clear();
    Story* story = app.stories.findById(storyId);
    if (story == nullptr || story->getAuthorId() != app.currentId())
    {
        return;
    }
    for (int i = story->viewerCount() - 1; i >= 0; i--)
    {
        int viewer = story->viewerAt(i);
        if (app.users.findById(viewer) != nullptr && app.rules.canSeePerson(app.currentId(), viewer))
        {
            viewerIds.add(viewer);
        }
    }
}

void StoryViewersScreen::updateContent()
{
    scroll.setContentHeight(16.0f + viewerIds.count() * rowHeight);
    scroll.update();
    scroll.beginInput();
    float y = scroll.getBounds().y - scroll.scrollY() + 8.0f;
    int picked = 0;
    for (int i = 0; i < viewerIds.count(); i++)
    {
        Rectangle row = Rectangle{ 0.0f, y + i * rowHeight, area.width, rowHeight };
        if (Viewport::over(row))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                picked = viewerIds[i];
            }
        }
    }
    scroll.endInput();
    if (picked != 0)
    {
        Links::openProfile(app, navigator(), picked);
    }
}

void StoryViewersScreen::drawContent() const
{
    Theme& theme = Theme::get();
    scroll.beginClip();
    float y = scroll.getBounds().y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < viewerIds.count(); i++)
    {
        Account* person = app.users.findById(viewerIds[i]);
        float rowTop = y + i * rowHeight;
        if (person == nullptr)
        {
            continue;
        }
        Rectangle row = Rectangle{ 0.0f, rowTop, area.width, rowHeight };
        if (Viewport::over(row))
        {
            DrawRectangleRec(row, Fade(theme.border, 0.4f));
        }
        Avatar face(app.images);
        face.setBounds(Rectangle{ 12.0f, rowTop + 10.0f, 44.0f, 44.0f });
        face.setSource(person->getAvatarName(), person->getDisplayName());
        face.setMaskColor(theme.background);
        face.draw();
        Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, area.width - 90.0f, true), 68.0f, rowTop + 12.0f, 16.0f, theme.text, true);
        Painter::text(Painter::fitted("@" + person->getUsername(), 13.0f, area.width - 90.0f), 68.0f, rowTop + 34.0f, 13.0f, theme.subtext);
    }
    scroll.endClip();
    scroll.draw();
    if (viewerIds.isEmpty())
    {
        Painter::textCentered("No one has seen this story yet", Rectangle{ 0.0f, area.y + 80.0f, area.width, 24.0f }, 17.0f, theme.subtext);
    }
}
