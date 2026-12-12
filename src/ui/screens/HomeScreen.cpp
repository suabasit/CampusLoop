#include "ui/screens/HomeScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/cards/PostCardFactory.h"
#include "ui/Painter.h"
#include "services/FeedService.h"
#include "core/Theme.h"
#include "services/CalmMode.h"
#include "ui/screens/StoryScreen.h"
#include "ui/screens/NewStoryScreen.h"

namespace
{
    const float cardGap = 8.0f;
    const float topSpace = 8.0f;
    const float chipBarHeight = 48.0f;
    const float rowSpace = StoryRow::height + 8.0f;
}

HomeScreen::HomeScreen(AppContext& context)
    : Screen(context, "Home"), order(&newest), orderIndex(0), shown(pageSize),
    totalFollowed(0), knownPostCount(-1), knownFlags(-1), layoutWidth(-1.0f), dirty(true),
    scrolledDistance(0.0f), lastScrollY(0.0f), calmReminded(false), storyRow(context)
{
    orderButtons[0].setLabel("Newest");
    orderButtons[1].setLabel("Most liked");
    orderButtons[2].setLabel("Following");
}

HomeScreen::~HomeScreen()
{
    clearCards();
}

bool HomeScreen::usesTopBar() const
{
    return false;
}

void HomeScreen::clearCards()
{
    for (int i = 0; i < cards.count(); i++)
    {
        delete cards[i];
    }
    cards.clear();
}

void HomeScreen::watchScrolling()
{
    float now = scroll.scrollY();
    float moved = now - lastScrollY;
    if (moved < 0.0f)
    {
        moved = -moved;
    }
    lastScrollY = now;
    if (!CalmMode::isOn(app.config) || calmReminded)
    {
        return;
    }
    scrolledDistance = scrolledDistance + moved;
    if (scrolledDistance > 8000.0f)
    {
        calmReminded = true;
        navigator().say("You have scrolled a long way. Maybe take a short break?");
    }
}

void HomeScreen::onShow()
{
    scrolledDistance = 0.0f;
    calmReminded = false;
    storyRow.refresh();
    refresh();
}

bool HomeScreen::handleStoryRow(float rowTop)
{
    storyRow.place(rowTop, area.width);
    if (storyRow.handleArrows())
    {
        return false;
    }
    if (storyRow.addPressed())
    {
        navigator().push(new NewStoryScreen(app));
        return true;
    }
    int index = storyRow.pressedIndex();
    if (index == -1)
    {
        return false;
    }
    openStories(index);
    return true;
}

void HomeScreen::openStories(int index)
{
    if (index == 0 && !storyRow.hasStories(0))
    {
        navigator().push(new NewStoryScreen(app));
        return;
    }
    List<int> watchable;
    storyRow.collectWatchable(watchable);
    int start = watchable.indexOf(storyRow.authorAt(index));
    if (start == -1)
    {
        return;
    }
    navigator().push(new StoryScreen(app, watchable, start));
}

void HomeScreen::onResize()
{
    float chipWidth = (area.width - 24.0f - 16.0f) / 3.0f;
    for (int i = 0; i < 3; i++)
    {
        orderButtons[i].setBounds(Rectangle{ 12.0f + i * (chipWidth + 8.0f), area.y + 7.0f, chipWidth, 34.0f });
    }
    scroll.setBounds(Rectangle{ 0.0f, area.y + chipBarHeight, area.width, area.height - chipBarHeight });
}

void HomeScreen::refresh()
{
    clearCards();
    int viewerId = app.currentId();
    FeedService feed(app.posts, app.users, app.rules);

    List<Post*> notices;
    feed.collectNotices(viewerId, notices);
    List<Post*> followed;
    feed.collectFollowed(viewerId, *order, followed);
    totalFollowed = followed.count();

    for (int i = 0; i < notices.count(); i++)
    {
        PostCard* card = PostCardFactory::create(app, navigator(), *notices[i]);
        card->setBoardLink(true);
        cards.add(card);
    }
    int limit = shown;
    if (limit > followed.count())
    {
        limit = followed.count();
    }
    for (int i = 0; i < limit; i++)
    {
        cards.add(PostCardFactory::create(app, navigator(), *followed[i]));
    }

    knownPostCount = app.posts.count();
    knownFlags = app.posts.flagStamp();
    dirty = true;
}

void HomeScreen::relayout()
{
    layoutWidth = area.width;
    float total = topSpace + rowSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        total = total + cards[i]->measure(area.width) + cardGap;
    }
    scroll.setContentHeight(total + 16.0f);
    dirty = false;
}

void HomeScreen::chooseOrder(int index)
{
    orderIndex = index;
    if (index == 0)
    {
        order = &newest;
    }
    else if (index == 1)
    {
        order = &mostLiked;
    }
    else
    {
        order = &followingOnly;
    }
    shown = pageSize;
    scroll.scrollToTop();
    refresh();
}

void HomeScreen::updateContent()
{
    if (app.posts.count() != knownPostCount)
    {
        if (knownPostCount >= 0 && app.posts.count() > knownPostCount)
        {
            scroll.scrollToTop();
        }
        refresh();
    }
    if (app.posts.flagStamp() != knownFlags)
    {
        refresh();
    }
    if (layoutWidth != area.width || dirty)
    {
        relayout();
    }

    for (int i = 0; i < 3; i++)
    {
        if (i == orderIndex)
        {
            orderButtons[i].setStyle(ButtonFilled);
        }
        else
        {
            orderButtons[i].setStyle(ButtonOutline);
        }
        orderButtons[i].update();
        if (orderButtons[i].wasClicked())
        {
            chooseOrder(i);
            return;
        }
    }

    scroll.update();
    watchScrolling();
    if (scroll.isNearBottom(300.0f) && shown < totalFollowed)
    {
        shown = shown + pageSize;
        refresh();
        relayout();
    }

    storyRow.refreshIfNeeded();
    Rectangle view = scroll.getBounds();
    scroll.beginInput();
    if (handleStoryRow(view.y - scroll.scrollY()))
    {
        scroll.endInput();
        return;
    }
    float y = view.y - scroll.scrollY() + topSpace + rowSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        float height = cards[i]->getHeight();
        if (y + height >= view.y && y <= view.y + view.height)
        {
            cards[i]->setTop(y);
            cards[i]->update();
        }
        y = y + height + cardGap;
    }
    scroll.endInput();
}

void HomeScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(chipBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + chipBarHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    for (int i = 0; i < 3; i++)
    {
        orderButtons[i].draw();
    }

    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    storyRow.draw(view.y - scroll.scrollY(), area.width);
    float y = view.y - scroll.scrollY() + topSpace + rowSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        float height = cards[i]->getHeight();
        if (y + height >= view.y && y <= view.y + view.height)
        {
            cards[i]->setTop(y);
            cards[i]->draw();
        }
        y = y + height + cardGap;
    }
    scroll.endClip();
    scroll.draw();

    if (cards.isEmpty())
    {
        Rectangle message = Rectangle{ 0.0f, view.y + rowSpace + 60.0f, view.width, 24.0f };
        Painter::textCentered("Nothing here yet", message, 20.0f, theme.text);
        Rectangle hint = Rectangle{ 0.0f, view.y + rowSpace + 92.0f, view.width, 20.0f };
        Painter::textCentered("Follow people to fill your feed", hint, 15.0f, theme.subtext);
    }
}