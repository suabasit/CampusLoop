#include "ui/screens/StudyGroupsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/Group.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float rowHeight = 68.0f;
    const float stripHeight = 56.0f;
}

StudyGroupsScreen::StudyGroupsScreen(AppContext& context)
    : Screen(context, "Study groups"), createButton("Create", ButtonFilled), knownGroups(-1)
{
    nameBox.setPlaceholder("New group name");
    nameBox.setMaxLength(40);
}

void StudyGroupsScreen::onShow()
{
    rebuild();
}

void StudyGroupsScreen::onResize()
{
    nameBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f - 8.0f - 84.0f, 40.0f });
    createButton.setBounds(Rectangle{ area.width - 12.0f - 84.0f, area.y + 8.0f, 84.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight });
}

void StudyGroupsScreen::rebuild()
{
    ids.clear();
    List<Group*> mine;
    app.groups.collectFor(app.currentId(), GroupStudy, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        ids.add(mine[i]->getId());
    }
    knownGroups = app.groups.count();
}

void StudyGroupsScreen::createNow()
{
    try
    {
        Group* group = app.actions.createStudyGroup(app.currentId(), nameBox.getText(), "");
        nameBox.clear();
        rebuild();
        Links::openGroup(app, navigator(), group->getId());
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void StudyGroupsScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        if (Viewport::over(Rectangle{ 0.0f, y, area.width, rowHeight }))
        {
            Links::openGroup(app, navigator(), ids[i]);
            return;
        }
        y = y + rowHeight;
    }
}

void StudyGroupsScreen::updateContent()
{
    if (app.groups.count() != knownGroups)
    {
        rebuild();
    }
    nameBox.update();
    createButton.update();
    if (createButton.wasClicked() || nameBox.wasSubmitted())
    {
        createNow();
        return;
    }
    scroll.setContentHeight(ids.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void StudyGroupsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    nameBox.draw();
    createButton.draw();

    Rectangle view = scroll.getBounds();
    int me = app.currentId();
    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        Group* group = app.groups.findById(ids[i]);
        if (group != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            Vector2 center = Vector2{ 36.0f, y + rowHeight / 2.0f };
            DrawCircleV(center, 22.0f, Fade(theme.accent, 0.15f));
            Painter::icon("users", Rectangle{ center.x - 12.0f, center.y - 12.0f, 24.0f, 24.0f }, theme.accent);
            Painter::text(Painter::fitted(group->getName(), 17.0f, area.width - 110.0f), 72.0f, y + 14.0f, 17.0f, theme.text);
            std::string line = std::to_string(group->memberCount()) + " members - " + Role::forCode(group->roleOf(me)).name();
            Painter::text(line, 72.0f, y + 38.0f, 13.0f, theme.subtext);
            Painter::icon("forward", Rectangle{ area.width - 40.0f, y + 24.0f, 20.0f, 20.0f }, theme.subtext);
            DrawRectangle(72, static_cast<int>(y + rowHeight) - 1, static_cast<int>(area.width) - 72, 1, theme.border);
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (ids.isEmpty())
    {
        Painter::textCentered("No study groups yet", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Type a name above and tap Create", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}