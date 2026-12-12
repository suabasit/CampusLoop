#include "ui/screens/ExploreScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "services/SearchEngine.h"
#include "services/NewestOrder.h"
#include "core/Theme.h"
#include "core/TextParser.h"
#include "services/SuggestionService.h"
#include "ui/FollowHelper.h"

namespace
{
    const float searchBarHeight = 56.0f;
    const float personRow = 56.0f;
    const int maxPeople = 5;
    const int maxTags = 10;
}

ExploreScreen::ExploreScreen(AppContext& context)
    : Screen(context, "Explore"), lastQuery(""), knownPostCount(-1), knownFlags(-1), layoutWidth(-1.0f),
    tagLabelY(-1.0f), peopleLabelY(-1.0f), peopleTop(-1.0f), postsLabelY(-1.0f), gridTop(0.0f),
    searching(false), dirty(true), clearAllRect(Rectangle{ 0, 0, 0, 0 }), recentLabelY(-1.0f), showRecent(false), suggestLabelY(-1.0f), suggestTop(-1.0f)
{
    searchBox.setPlaceholder("Search people, posts and #tags");
    searchBox.setMaxLength(40);
}

bool ExploreScreen::usesTopBar() const
{
    return false;
}

void ExploreScreen::onShow()
{
    rebuild();
}

void ExploreScreen::onResize()
{
    searchBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + searchBarHeight, area.width, area.height - searchBarHeight });
}

void ExploreScreen::rebuild()
{
    people.clear();
    tagNames.clear();
    grid.clear();
    std::string query = searchBox.getText();
    lastQuery = query;
    int me = app.currentId();
    searching = !TextParser::isBlank(query);
    recentTerms.clear();
    app.history.collect(me, recentTerms);
    showRecent = !searching && !recentTerms.isEmpty();

    suggestedIds.clear();
    suggestedCounts.clear();
    if (!searching)
    {
        SuggestionService suggestions(app.users, app.rules);
        suggestions.collectFor(me, suggestedIds, suggestedCounts);
    }

    List<Post*> shown;
    if (!searching)
    {
        for (int i = 0; i < app.posts.count(); i++)
        {
            Post* post = app.posts.at(i);
            Account* author = app.users.findById(post->getAuthorId());
            if (author == nullptr || author->isPrivate() || author->getId() == me)
            {
                continue;
            }
            if (!app.rules.showInFeed(me, *post))
            {
                continue;
            }
            shown.add(post);
        }
        NewestOrder newest;
        newest.apply(shown);

        List<std::string> names;
        List<int> counts;
        for (int i = 0; i < app.posts.tagCount(); i++)
        {
            names.add(app.posts.tagNameAt(i));
            counts.add(app.posts.tagUseCount(i));
        }
        for (int i = 1; i < counts.count(); i++)
        {
            int c = counts[i];
            std::string n = names[i];
            int j = i - 1;
            while (j >= 0 && counts[j] < c)
            {
                counts[j + 1] = counts[j];
                names[j + 1] = names[j];
                j--;
            }
            counts[j + 1] = c;
            names[j + 1] = n;
        }
        for (int i = 0; i < names.count() && i < maxTags; i++)
        {
            tagNames.add(names[i]);
        }
    }
    else
    {
        std::string personQuery = query;
        if (personQuery[0] == '@')
        {
            personQuery = personQuery.substr(1);
        }
        List<Account*> found;
        SearchEngine::findPeople(app.users, personQuery, found);
        for (int i = 0; i < found.count() && people.count() < maxPeople; i++)
        {
            if (app.rules.canSeePerson(me, found[i]->getId()))
            {
                people.add(found[i]->getId());
            }
        }
        List<Post*> matched;
        SearchEngine::findPosts(app.posts, query, matched);
        for (int i = 0; i < matched.count(); i++)
        {
            if (app.rules.canSeePost(me, *matched[i]) && !app.rules.isGroupPost(*matched[i]) && !app.rules.isArchivedPost(*matched[i]))
            {
                shown.add(matched[i]);
            }
        }
    }
    grid.fill(app, navigator(), shown);
    knownPostCount = app.posts.count();
    knownFlags = app.posts.flagStamp();
    dirty = true;
}

void ExploreScreen::relayout()
{
    layoutWidth = area.width;
    chipRects.clear();
    tagLabelY = -1.0f;
    peopleLabelY = -1.0f;
    peopleTop = -1.0f;
    postsLabelY = -1.0f;
    recentRects.clear();
    removeRects.clear();
    recentLabelY = -1.0f;
    suggestLabelY = -1.0f;
    suggestTop = -1.0f;

    float y = 8.0f;
    if (showRecent)
    {
        recentLabelY = y;
        clearAllRect = Rectangle{ area.width - 12.0f - 80.0f, y - 4.0f, 80.0f, 30.0f };
        y = y + 28.0f;
        for (int i = 0; i < recentTerms.count(); i++)
        {
            recentRects.add(Rectangle{ 0.0f, y + i * 44.0f, area.width - 52.0f, 44.0f });
            removeRects.add(Rectangle{ area.width - 52.0f, y + i * 44.0f, 52.0f, 44.0f });
        }
        y = y + recentTerms.count() * 44.0f + 12.0f;
    }
    if (!searching)
    {
        if (!suggestedIds.isEmpty())
        {
            suggestLabelY = y;
            y = y + 28.0f;
            suggestTop = y;
            y = y + suggestedIds.count() * personRow + 12.0f;
        }
        if (!tagNames.isEmpty())
        {
            tagLabelY = y;
            y = y + 28.0f;
            float x = 12.0f;
            float rowY = y;
            for (int i = 0; i < tagNames.count(); i++)
            {
                float w = Painter::width("#" + tagNames[i], 14.0f) + 24.0f;
                if (x + w > area.width - 12.0f && x > 12.0f)
                {
                    x = 12.0f;
                    rowY = rowY + 40.0f;
                }
                chipRects.add(Rectangle{ x, rowY, w, 32.0f });
                x = x + w + 8.0f;
            }
            y = rowY + 32.0f + 16.0f;
        }
    }
    else
    {
        if (!people.isEmpty())
        {
            peopleLabelY = y;
            y = y + 28.0f;
            peopleTop = y;
            y = y + people.count() * personRow + 8.0f;
        }
        if (grid.count() > 0)
        {
            postsLabelY = y;
            y = y + 28.0f;
        }
    }
    gridTop = y;
    scroll.setContentHeight(gridTop + grid.height(area.width) + 24.0f);
    dirty = false;
}

void ExploreScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    float origin = scroll.getBounds().y - scroll.scrollY();
    int me = app.currentId();

    if (showRecent)
    {
        Rectangle all = clearAllRect;
        all.y = all.y + origin;
        if (Viewport::over(all))
        {
            app.history.clearAll(me);
            rebuild();
            return;
        }
        for (int i = 0; i < recentRects.count(); i++)
        {
            Rectangle row = recentRects[i];
            row.y = row.y + origin;
            Rectangle cross = removeRects[i];
            cross.y = cross.y + origin;
            if (Viewport::over(cross))
            {
                app.history.remove(me, recentTerms[i]);
                rebuild();
                return;
            }
            if (Viewport::over(row))
            {
                searchBox.setText(recentTerms[i]);
                searchBox.focus();
                return;
            }
        }
    }

    if (!searching)
    {
        for (int i = 0; i < suggestedIds.count(); i++)
        {
            float rowY = origin + suggestTop + i * personRow;
            Rectangle button = Rectangle{ area.width - 108.0f, rowY + 12.0f, 96.0f, 32.0f };
            if (Viewport::over(button))
            {
                FollowHelper::toggle(app, navigator(), suggestedIds[i]);
                rebuild();
                return;
            }
            if (Viewport::over(Rectangle{ 0.0f, rowY, area.width, personRow }))
            {
                Links::openProfile(app, navigator(), suggestedIds[i]);
                return;
            }
        }
        for (int i = 0; i < chipRects.count(); i++)
        {
            Rectangle box = chipRects[i];
            box.y = box.y + origin;
            if (Viewport::over(box))
            {
                Links::openTag(app, navigator(), tagNames[i]);
                return;
            }
        }
    }
    else
    {
        for (int i = 0; i < people.count(); i++)
        {
            Rectangle row = Rectangle{ 0.0f, origin + peopleTop + i * personRow, area.width, personRow };
            if (Viewport::over(row))
            {
                remember(lastQuery);
                Links::openProfile(app, navigator(), people[i]);
                return;
            }
        }
    }
    int id = grid.hit(origin + gridTop, area.width);
    if (id != 0)
    {
        if (searching)
        {
            remember(lastQuery);
        }
        Links::openPost(app, navigator(), id);
    }
}

void ExploreScreen::updateContent()
{
    if (app.posts.count() != knownPostCount || app.posts.flagStamp() != knownFlags)
    {
        rebuild();
    }
    searchBox.update();
    if (searchBox.wasSubmitted() && searching)
    {
        remember(searchBox.getText());
    }
    if (searchBox.getText() != lastQuery)
    {
        rebuild();
        scroll.scrollToTop();
    }
    if (dirty || layoutWidth != area.width)
    {
        relayout();
    }

    scroll.update();
    scroll.beginInput();
    float origin = scroll.getBounds().y - scroll.scrollY();
    for (int i = 0; i < chipRects.count(); i++)
    {
        Rectangle box = chipRects[i];
        box.y = box.y + origin;
        if (Viewport::over(box))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
        }
    }
    handleTaps();
    scroll.endInput();
}

void ExploreScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(searchBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + searchBarHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    searchBox.draw();

    float origin = scroll.getBounds().y - scroll.scrollY();
    scroll.beginClip();
    if (recentLabelY >= 0.0f)
    {
        Painter::text("Recent searches", 12.0f, origin + recentLabelY + 2.0f, 16.0f, theme.text);
        Rectangle all = clearAllRect;
        all.y = all.y + origin;
        Painter::textCentered("Clear all", all, 14.0f, theme.accent);
        for (int i = 0; i < recentTerms.count(); i++)
        {
            Rectangle row = recentRects[i];
            row.y = row.y + origin;
            Rectangle cross = removeRects[i];
            cross.y = cross.y + origin;
            Painter::icon("search", Rectangle{ 14.0f, row.y + 12.0f, 20.0f, 20.0f }, theme.subtext);
            Painter::text(Painter::fitted(recentTerms[i], 16.0f, row.width - 60.0f), 46.0f, row.y + 13.0f, 16.0f, theme.text);
            Painter::icon("close", Rectangle{ cross.x + 16.0f, cross.y + 12.0f, 20.0f, 20.0f }, theme.subtext);
        }
    }
    if (suggestLabelY >= 0.0f)
    {
        Painter::text("Suggested for you", 12.0f, origin + suggestLabelY + 2.0f, 16.0f, theme.text);
        for (int i = 0; i < suggestedIds.count(); i++)
        {
            Account* person = app.users.findById(suggestedIds[i]);
            if (person == nullptr)
            {
                continue;
            }
            float y = origin + suggestTop + i * personRow;
            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 8.0f, 40.0f, 40.0f });
            face.setSource(person->getAvatarName(), person->getDisplayName());
            face.setMaskColor(theme.background);
            face.draw();
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, area.width - 190.0f, true), 64.0f, y + 9.0f, 16.0f, theme.text, true);
            std::string line = "Followed by " + std::to_string(suggestedCounts[i]) + " you follow";
            if (suggestedCounts[i] == 1)
            {
                line = "Followed by 1 you follow";
            }
            Painter::text(Painter::fitted(line, 13.0f, area.width - 190.0f), 64.0f, y + 31.0f, 13.0f, theme.subtext);

            Rectangle button = Rectangle{ area.width - 108.0f, y + 12.0f, 96.0f, 32.0f };
            Painter::roundRect(button, 8.0f, theme.accent);
            Painter::textCentered("Follow", button, 14.0f, WHITE);
        }
    }
    if (tagLabelY >= 0.0f)
    {
        Painter::text("Trending tags", 12.0f, origin + tagLabelY + 2.0f, 16.0f, theme.text);
        for (int i = 0; i < chipRects.count(); i++)
        {
            Rectangle box = chipRects[i];
            box.y = box.y + origin;
            Painter::roundOutline(box, 16.0f, theme.border, theme.surface, 1.5f);
            Painter::textCentered("#" + tagNames[i], box, 14.0f, theme.accent);
        }
    }
    if (peopleLabelY >= 0.0f)
    {
        Painter::text("People", 12.0f, origin + peopleLabelY + 2.0f, 16.0f, theme.text);
        for (int i = 0; i < people.count(); i++)
        {
            Account* person = app.users.findById(people[i]);
            if (person == nullptr)
            {
                continue;
            }
            float y = origin + peopleTop + i * personRow;
            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 8.0f, 40.0f, 40.0f });
            face.setSource(person->getAvatarName(), person->getDisplayName());
            face.setMaskColor(theme.background);
            face.draw();
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, area.width - 80.0f, true), 64.0f, y + 9.0f, 16.0f, theme.text, true);
            Painter::text(Painter::fitted("@" + person->getUsername() + " - " + person->getBadge(), 13.0f, area.width - 80.0f), 64.0f, y + 31.0f, 13.0f, theme.subtext);
        }
    }
    if (postsLabelY >= 0.0f)
    {
        Painter::text("Posts", 12.0f, origin + postsLabelY + 2.0f, 16.0f, theme.text);
    }
    grid.draw(origin + gridTop, area.width);
    scroll.endClip();
    scroll.draw();

    if (searching && people.isEmpty() && grid.count() == 0)
    {
        Painter::textCentered("No results", Rectangle{ 0.0f, area.y + 120.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
    if (!searching && grid.count() == 0 && tagNames.isEmpty())
    {
        Painter::textCentered("Nothing to explore yet", Rectangle{ 0.0f, area.y + 120.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}
void ExploreScreen::remember(const std::string& term)
{
    app.history.add(app.currentId(), term);
    recentTerms.clear();
    app.history.collect(app.currentId(), recentTerms);
}