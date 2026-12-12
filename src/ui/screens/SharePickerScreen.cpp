#include "ui/screens/SharePickerScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Avatar.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

namespace
{
    const float rowHeight = 64.0f;
    const float searchBarHeight = 56.0f;
}

SharePickerScreen::SharePickerScreen(AppContext& context, int id)
    : Screen(context, "Share with"), postId(id), lastQuery("")
{
    searchBox.setPlaceholder("Search people");
    searchBox.setMaxLength(30);
}

void SharePickerScreen::onShow()
{
    load();
}

void SharePickerScreen::onResize()
{
    searchBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + searchBarHeight, area.width, area.height - searchBarHeight });
}

void SharePickerScreen::addPerson(int userId)
{
    int me = app.currentId();
    if (userId == me || allIds.contains(userId))
    {
        return;
    }
    if (app.users.findById(userId) == nullptr || !app.rules.canSeePerson(me, userId))
    {
        return;
    }
    allIds.add(userId);
}

void SharePickerScreen::load()
{
    allIds.clear();
    int me = app.currentId();
    List<Chat*> chats;
    app.chats.collectFor(me, chats);
    for (int i = 0; i < chats.count(); i++)
    {
        addPerson(chats[i]->otherUser(me));
    }
    List<int> following;
    app.users.getFollowing(me, following);
    for (int i = 0; i < following.count(); i++)
    {
        addPerson(following[i]);
    }
    filter();
}

void SharePickerScreen::filter()
{
    shownIds.clear();
    std::string query = searchBox.getText();
    for (int i = 0; i < allIds.count(); i++)
    {
        Account* person = app.users.findById(allIds[i]);
        if (person == nullptr)
        {
            continue;
        }
        bool match = TextParser::isBlank(query);
        if (!match && TextParser::containsIgnoreCase(person->getUsername(), query))
        {
            match = true;
        }
        if (!match && TextParser::containsIgnoreCase(person->getDisplayName(), query))
        {
            match = true;
        }
        if (match)
        {
            shownIds.add(allIds[i]);
        }
    }
    lastQuery = query;
    scroll.setContentHeight(shownIds.count() * rowHeight + 16.0f);
    scroll.scrollToTop();
}

void SharePickerScreen::shareWith(int userId)
{
    Account* person = app.users.findById(userId);
    if (person == nullptr)
    {
        return;
    }
    try
    {
        app.actions.sharePost(app.currentId(), postId, userId);
        navigator().say("Sent to " + person->getDisplayName());
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void SharePickerScreen::updateContent()
{
    if (app.posts.findById(postId) == nullptr)
    {
        navigator().pop();
        return;
    }
    searchBox.update();
    if (searchBox.getText() != lastQuery)
    {
        filter();
    }
    scroll.update();
    scroll.beginInput();
    float y = scroll.getBounds().y - scroll.scrollY() + 8.0f;
    int chosen = 0;
    for (int i = 0; i < shownIds.count(); i++)
    {
        if (Viewport::over(Rectangle{ 0.0f, y, area.width, rowHeight }))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                chosen = shownIds[i];
            }
        }
        y = y + rowHeight;
    }
    scroll.endInput();
    if (chosen != 0)
    {
        shareWith(chosen);
    }
}

void SharePickerScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(searchBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + searchBarHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    searchBox.draw();

    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < shownIds.count(); i++)
    {
        Account* person = app.users.findById(shownIds[i]);
        if (person != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 10.0f, 44.0f, 44.0f });
            face.setSource(person->getAvatarName(), person->getDisplayName());
            face.setMaskColor(theme.background);
            face.draw();
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, area.width - 140.0f, true), 68.0f, y + 12.0f, 16.0f, theme.text, true);
            Painter::text(Painter::fitted("@" + person->getUsername(), 13.0f, area.width - 140.0f), 68.0f, y + 34.0f, 13.0f, theme.subtext);
            Painter::icon("send", Rectangle{ area.width - 42.0f, y + 21.0f, 22.0f, 22.0f }, theme.accent);
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (shownIds.isEmpty())
    {
        Painter::textCentered("No one to share with", Rectangle{ 0.0f, view.y + 60.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Follow people or start a chat first", Rectangle{ 0.0f, view.y + 90.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}
