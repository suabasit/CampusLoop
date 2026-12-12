#include "ui/screens/PeopleListScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/FollowHelper.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/TextParser.h"

namespace
{
    const float rowHeight = 64.0f;
    const float searchBarHeight = 56.0f;

    std::string titleFor(bool followers)
    {
        if (followers)
        {
            return "Followers";
        }
        return "Following";
    }
}

PeopleListScreen::PeopleListScreen(AppContext& context, int owner, bool showFollowers)
    : Screen(context, titleFor(showFollowers)), ownerId(owner), followers(showFollowers),
    lastQuery(""), available(true)
{
    searchBox.setPlaceholder("Search");
    searchBox.setMaxLength(30);
}

void PeopleListScreen::onShow()
{
    load();
}

void PeopleListScreen::onResize()
{
    searchBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + searchBarHeight, area.width, area.height - searchBarHeight });
}

void PeopleListScreen::load()
{
    allIds.clear();
    available = app.rules.canSeeContentOf(app.currentId(), ownerId);
    if (available)
    {
        List<int> raw;
        if (followers)
        {
            app.users.getFollowers(ownerId, raw);
        }
        else
        {
            app.users.getFollowing(ownerId, raw);
        }
        for (int i = 0; i < raw.count(); i++)
        {
            if (app.users.findById(raw[i]) != nullptr && app.rules.canSeePerson(app.currentId(), raw[i]))
            {
                allIds.add(raw[i]);
            }
        }
    }
    filter();
}

void PeopleListScreen::filter()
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

void PeopleListScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < shownIds.count(); i++)
    {
        int id = shownIds[i];
        Rectangle row = Rectangle{ 0.0f, y, area.width, rowHeight };
        Rectangle button = Rectangle{ area.width - 108.0f, y + 16.0f, 96.0f, 32.0f };
        if (id != app.currentId() && Viewport::over(button))
        {
            FollowHelper::toggle(app, navigator(), id);
            return;
        }
        if (Viewport::over(row))
        {
            Links::openProfile(app, navigator(), id);
            return;
        }
        y = y + rowHeight;
    }
}

void PeopleListScreen::updateContent()
{
    searchBox.update();
    if (searchBox.getText() != lastQuery)
    {
        filter();
    }
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void PeopleListScreen::drawContent() const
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
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, area.width - 190.0f, true), 68.0f, y + 12.0f, 16.0f, theme.text, true);
            Painter::text(Painter::fitted("@" + person->getUsername() + " - " + person->getBadge(), 13.0f, area.width - 190.0f), 68.0f, y + 34.0f, 13.0f, theme.subtext);

            if (shownIds[i] != app.currentId())
            {
                Rectangle button = Rectangle{ area.width - 108.0f, y + 16.0f, 96.0f, 32.0f };
                std::string label = FollowHelper::labelFor(app, shownIds[i]);
                if (label == "Follow")
                {
                    Painter::roundRect(button, 8.0f, theme.accent);
                    Painter::textCentered(label, button, 14.0f, WHITE);
                }
                else
                {
                    Painter::roundOutline(button, 8.0f, theme.border, theme.surface, 1.5f);
                    Painter::textCentered(label, button, 14.0f, theme.text);
                }
            }
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (shownIds.isEmpty())
    {
        std::string message = "No one here yet";
        if (!available)
        {
            message = "This account is private";
        }
        else if (!allIds.isEmpty())
        {
            message = "No results";
        }
        Painter::textCentered(message, Rectangle{ 0.0f, view.y + 60.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}