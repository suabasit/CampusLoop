#include "ui/screens/ProfileScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/screens/PeopleListScreen.h"
#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/FollowRequestsScreen.h"
#include "ui/screens/SettingsScreen.h"
#include "ui/cards/PostCardFactory.h"
#include "ui/widgets/Avatar.h"
#include "ui/FollowHelper.h"
#include "ui/Painter.h"
#include "ui/RichText.h"
#include "ui/Viewport.h"
#include "services/NewestOrder.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "services/AchievementService.h"
#include "ui/screens/CollectionScreen.h"
#include "ui/screens/StoryScreen.h"
#include "ui/screens/HighlightEditScreen.h"
#include "ui/screens/InsightsScreen.h"

namespace
{
    const float stripHeight = 44.0f;
    const float buttonHeight = 38.0f;
    const float menuWidth = 190.0f;
    const float menuRow = 44.0f;
    const int askBlock = 1;
    const float highlightSlot = 76.0f;
    const float highlightCircle = 62.0f;

    std::string titleFor(AppContext& context, int id)
    {
        Account* user = context.users.findById(id);
        if (user == nullptr)
        {
            return "Profile";
        }
        return user->getDisplayName();
    }
}

ProfileScreen::ProfileScreen(AppContext& context, int id, bool tab)
    : Screen(context, titleFor(context, id)), userId(id), asTab(tab),
    knownPostCount(-1), knownFlags(-1), postTotal(0), streakDays(0), menuOpen(false), layoutWidth(-1.0f), bioHeight(0.0f),
    buttonsOff(0.0f), tabsOff(0.0f), gridOff(0.0f), tileSize(0.0f), dirty(true),
    activeTab(0), knownSaved(-1), knownStories(-1), highlightsOff(0.0f), highlightsHeight(0.0f), highlightShift(0.0f)
{
    gearButton.setIcon("gear");
    gearButton.setStyle(ButtonPlain);
    gearButton.setTooltip("Settings");
    moreButton.setIcon("dots");
    moreButton.setStyle(ButtonOutline);
    moreButton.setTooltip("More");
    primaryButton.setStyle(ButtonFilled);
    secondaryButton.setStyle(ButtonOutline);
}

ProfileScreen::~ProfileScreen()
{
    clearTiles();
}

bool ProfileScreen::usesTopBar() const
{
    return !asTab;
}

Account* ProfileScreen::findUser() const
{
    return app.users.findById(userId);
}

bool ProfileScreen::isOwn() const
{
    return userId == app.currentId();
}

bool ProfileScreen::unavailable() const
{
    if (findUser() == nullptr)
    {
        return true;
    }
    if (isOwn())
    {
        return false;
    }
    return app.relations.has(userId, app.currentId(), RelationBlock);
}

bool ProfileScreen::blockedByMe() const
{
    if (isOwn())
    {
        return false;
    }
    return app.relations.has(app.currentId(), userId, RelationBlock);
}

bool ProfileScreen::showsContent() const
{
    if (unavailable() || blockedByMe())
    {
        return false;
    }
    return app.rules.canSeeContentOf(app.currentId(), userId);
}

int ProfileScreen::pendingCount() const
{
    List<int> ids;
    app.users.getPendingRequestsFor(userId, ids);
    return ids.count();
}

float ProfileScreen::countWidth() const
{
    return (area.width - 112.0f - 12.0f) / 3.0f;
}

Rectangle ProfileScreen::countRect(float top, int index) const
{
    float blockWidth = countWidth();
    return Rectangle{ 112.0f + index * blockWidth, top + 26.0f, blockWidth, 52.0f };
}

Rectangle ProfileScreen::menuRect() const
{
    Rectangle button = moreButton.getBounds();
    return Rectangle{ button.x + button.width - menuWidth, button.y + button.height + 4.0f, menuWidth, menuRow * 3.0f };
}

bool ProfileScreen::showingSaved() const
{
    return isOwn() && activeTab == 1;
}

Rectangle ProfileScreen::tabRect(float top, int index) const
{
    float half = area.width / 2.0f;
    return Rectangle{ index * half, top + tabsOff, half, 38.0f };
}

float ProfileScreen::savedRowHeight() const
{
    return 60.0f;
}

bool ProfileScreen::showsHighlights() const
{
    if (!showsContent())
    {
        return false;
    }
    if (isOwn())
    {
        return true;
    }
    return !highlightIds.isEmpty();
}

int ProfileScreen::highlightSlots() const
{
    if (isOwn())
    {
        return highlightIds.count() + 1;
    }
    return highlightIds.count();
}

Rectangle ProfileScreen::highlightRect(float top, int slot) const
{
    float x = 12.0f + slot * highlightSlot - highlightShift + (highlightSlot - highlightCircle) / 2.0f;
    return Rectangle{ x, top + highlightsOff + 6.0f, highlightCircle, highlightCircle };
}

Rectangle ProfileScreen::highlightArrow(float top, bool right) const
{
    float x = 4.0f;
    if (right)
    {
        x = area.width - 32.0f;
    }
    return Rectangle{ x, top + highlightsOff + 23.0f, 28.0f, 28.0f };
}

float ProfileScreen::maxHighlightShift() const
{
    float extra = 24.0f + highlightSlots() * highlightSlot - area.width;
    if (extra < 0.0f)
    {
        return 0.0f;
    }
    return extra;
}

bool ProfileScreen::handleHighlightTap(float top)
{
    if (!showsHighlights())
    {
        return false;
    }
    if (highlightShift > 0.0f && Viewport::over(highlightArrow(top, false)))
    {
        highlightShift = highlightShift - highlightSlot * 3.0f;
        if (highlightShift < 0.0f)
        {
            highlightShift = 0.0f;
        }
        return true;
    }
    if (highlightShift < maxHighlightShift() && Viewport::over(highlightArrow(top, true)))
    {
        highlightShift = highlightShift + highlightSlot * 3.0f;
        if (highlightShift > maxHighlightShift())
        {
            highlightShift = maxHighlightShift();
        }
        return true;
    }
    for (int slot = 0; slot < highlightSlots(); slot++)
    {
        if (!Viewport::over(highlightRect(top, slot)))
        {
            continue;
        }
        int index = slot;
        if (isOwn())
        {
            if (slot == 0)
            {
                navigator().push(new HighlightEditScreen(app, 0));
                return true;
            }
            index = slot - 1;
        }
        navigator().push(new StoryScreen(app, highlightIds[index]));
        return true;
    }
    return false;
}

void ProfileScreen::drawHighlights(float top) const
{
    if (!showsHighlights())
    {
        return;
    }
    Theme& theme = Theme::get();
    for (int slot = 0; slot < highlightSlots(); slot++)
    {
        Rectangle circle = highlightRect(top, slot);
        if (circle.x + circle.width < 0.0f || circle.x > area.width)
        {
            continue;
        }
        Vector2 center = Vector2{ circle.x + highlightCircle / 2.0f, circle.y + highlightCircle / 2.0f };
        float radius = highlightCircle / 2.0f;
        Rectangle label = Rectangle{ circle.x - 7.0f, circle.y + highlightCircle + 6.0f, highlightCircle + 14.0f, 16.0f };
        int index = slot;
        if (isOwn())
        {
            if (slot == 0)
            {
                DrawRing(center, radius - 1.5f, radius, 0.0f, 360.0f, 48, theme.border);
                Painter::icon("plus", Rectangle{ center.x - 13.0f, center.y - 13.0f, 26.0f, 26.0f }, theme.text);
                Painter::textCentered("New", label, 12.0f, theme.text);
                continue;
            }
            index = slot - 1;
        }
        Highlight* highlight = app.stories.findHighlight(highlightIds[index]);
        if (highlight == nullptr)
        {
            continue;
        }
        Story* cover = app.stories.findById(highlight->coverStoryId());
        Texture2D texture = Texture2D{};
        Rectangle inner = Rectangle{ circle.x + 4.0f, circle.y + 4.0f, highlightCircle - 8.0f, highlightCircle - 8.0f };
        if (cover != nullptr && app.images.getTexture(cover->getImageName(), texture) && texture.width > 0 && texture.height > 0)
        {
            float edge = static_cast<float>(texture.width);
            if (texture.height < texture.width)
            {
                edge = static_cast<float>(texture.height);
            }
            Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
            DrawTexturePro(texture, source, inner, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
            DrawRing(center, inner.width / 2.0f, inner.width / 2.0f * 1.5f, 0.0f, 360.0f, 48, theme.background);
        }
        else
        {
            DrawCircleV(center, inner.width / 2.0f, theme.border);
            Painter::icon("story", Rectangle{ center.x - 12.0f, center.y - 12.0f, 24.0f, 24.0f }, theme.subtext);
        }
        DrawRing(center, radius - 1.5f, radius, 0.0f, 360.0f, 48, theme.border);
        Painter::textCentered(Painter::fitted(highlight->getName(), 12.0f, label.width), label, 12.0f, theme.text);
    }
    if (highlightShift > 0.0f)
    {
        Rectangle arrow = highlightArrow(top, false);
        DrawCircleV(Vector2{ arrow.x + 14.0f, arrow.y + 14.0f }, 14.0f, Fade(theme.surface, 0.95f));
        Painter::icon("back", Rectangle{ arrow.x + 5.0f, arrow.y + 5.0f, 18.0f, 18.0f }, theme.text);
    }
    if (highlightShift < maxHighlightShift())
    {
        Rectangle arrow = highlightArrow(top, true);
        DrawCircleV(Vector2{ arrow.x + 14.0f, arrow.y + 14.0f }, 14.0f, Fade(theme.surface, 0.95f));
        Painter::icon("forward", Rectangle{ arrow.x + 5.0f, arrow.y + 5.0f, 18.0f, 18.0f }, theme.text);
    }
}

void ProfileScreen::clearTiles()
{
    for (int i = 0; i < tiles.count(); i++)
    {
        delete tiles[i];
    }
    tiles.clear();
}

void ProfileScreen::onShow()
{
    refresh();
}

void ProfileScreen::onResize()
{
    float stripH = 0.0f;
    if (asTab)
    {
        stripH = stripHeight;
    }
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripH, area.width, area.height - stripH });
}

void ProfileScreen::refresh()
{
    clearTiles();
    postTotal = 0;
    streakDays = 0;
    knownPostCount = app.posts.count();
    knownFlags = app.posts.flagStamp();
    knownSaved = app.groups.savedVersion();
    knownStories = app.stories.changeStamp();
    collectionIds.clear();
    highlightIds.clear();
    if (findUser() != nullptr && showsContent())
    {
        List<Highlight*> owned;
        app.stories.collectHighlightsOf(userId, owned);
        for (int i = 0; i < owned.count(); i++)
        {
            bool visible = false;
            for (int j = 0; j < owned[i]->storyCount() && !visible; j++)
            {
                Story* story = app.stories.findById(owned[i]->storyIdAt(j));
                if (story != nullptr && app.rules.canSeeStory(app.currentId(), *story))
                {
                    visible = true;
                }
            }
            if (visible)
            {
                highlightIds.add(owned[i]->getId());
            }
        }
    }
    dirty = true;
    if (isOwn())
    {
        List<Collection*> mine;
        app.groups.collectCollections(userId, mine);
        for (int i = 0; i < mine.count(); i++)
        {
            collectionIds.add(mine[i]->getId());
        }
    }

    if (findUser() == nullptr)
    {
        return;
    }
    List<Post*> all;
    app.posts.collectByAuthor(userId, all);
    List<Post*> mine;
    for (int i = 0; i < all.count(); i++)
    {
        if (!app.rules.isGroupPost(*all[i]) && !app.posts.isArchived(all[i]->getId()) && app.rules.isLivePost(*all[i]))
        {
            mine.add(all[i]);
        }
    }
    postTotal = mine.count();

    if (showsContent())
    {
        AchievementService stats(app.posts, app.users);
        streakDays = stats.streakFor(userId);
    }


    if (!showsContent())
    {
        return;
    }
    NewestOrder newest;
    newest.apply(mine);
    for (int i = 0; i < mine.count(); i++)
    {
        if (app.posts.isPinned(mine[i]->getId()))
        {
            tiles.add(PostCardFactory::create(app, navigator(), *mine[i]));
        }
    }
    for (int i = 0; i < mine.count(); i++)
    {
        if (!app.posts.isPinned(mine[i]->getId()))
        {
            tiles.add(PostCardFactory::create(app, navigator(), *mine[i]));
        }
    }
}

void ProfileScreen::relayout()
{
    layoutWidth = area.width;
    bioHeight = 0.0f;
    Account* user = findUser();
    if (user != nullptr && !user->getBio().empty())
    {
        bioHeight = RichText::height(user->getBio(), area.width - 32.0f, 15.0f, 3.0f) + 8.0f;
    }
    buttonsOff = 156.0f + bioHeight + 12.0f;
    highlightsOff = buttonsOff + buttonHeight + 12.0f;
    highlightsHeight = 0.0f;
    if (showsHighlights())
    {
        highlightsHeight = highlightCircle + 34.0f;
    }
    tabsOff = highlightsOff + highlightsHeight + 2.0f;
    if (highlightShift > maxHighlightShift())
    {
        highlightShift = maxHighlightShift();
    }
    gridOff = tabsOff + 40.0f;
    tileSize = (area.width - 2.0f) / 3.0f;

    float gridHeight = 150.0f;
    if (showingSaved())
    {
        if (!collectionIds.isEmpty())
        {
            gridHeight = collectionIds.count() * savedRowHeight() + 8.0f;
        }
    }
    else if (!tiles.isEmpty())
    {
        int rows = (tiles.count() + 2) / 3;
        gridHeight = rows * (tileSize + 1.0f);
    }
    scroll.setContentHeight(gridOff + gridHeight + 24.0f);
    dirty = false;
}

void ProfileScreen::placeButtons(float top)
{
    primaryButton.setVisible(false);
    secondaryButton.setVisible(false);
    moreButton.setVisible(false);
    if (unavailable())
    {
        return;
    }

    float avail = area.width - 32.0f;
    float y = top + buttonsOff;
    Theme& theme = Theme::get();

    if (isOwn())
    {
        primaryButton.setVisible(true);
        primaryButton.setLabel("Edit profile");
        primaryButton.setStyle(ButtonOutline);
        primaryButton.clearTint();
        int pending = pendingCount();
        float half = (avail - 8.0f) / 2.0f;
        primaryButton.setBounds(Rectangle{ 16.0f, y, half, buttonHeight });
        secondaryButton.setVisible(true);
        secondaryButton.setBounds(Rectangle{ 16.0f + half + 8.0f, y, half, buttonHeight });
        if (pending > 0)
        {
            secondaryButton.setLabel("Requests (" + std::to_string(pending) + ")");
        }
        else
        {
            secondaryButton.setLabel("Insights");
        }
        return;
    }

    if (blockedByMe())
    {
        primaryButton.setVisible(true);
        primaryButton.setLabel("Unblock");
        primaryButton.setStyle(ButtonFilled);
        primaryButton.setTint(theme.danger);
        primaryButton.setBounds(Rectangle{ 16.0f, y, avail, buttonHeight });
        return;
    }

    float each = (avail - 38.0f - 16.0f) / 2.0f;
    std::string label = FollowHelper::labelFor(app, userId);
    primaryButton.setVisible(true);
    primaryButton.setLabel(label);
    primaryButton.clearTint();
    if (label == "Follow")
    {
        primaryButton.setStyle(ButtonFilled);
    }
    else
    {
        primaryButton.setStyle(ButtonOutline);
    }
    primaryButton.setBounds(Rectangle{ 16.0f, y, each, buttonHeight });

    secondaryButton.setVisible(true);
    secondaryButton.setLabel("Message");
    secondaryButton.setBounds(Rectangle{ 16.0f + each + 8.0f, y, each, buttonHeight });

    moreButton.setVisible(true);
    moreButton.setBounds(Rectangle{ 16.0f + each * 2.0f + 16.0f, y, 38.0f, buttonHeight });
}

void ProfileScreen::onPrimary()
{
    if (isOwn())
    {
        navigator().push(new EditProfileScreen(app));
        return;
    }
    if (blockedByMe())
    {
        try
        {
            app.actions.unblock(app.currentId(), userId);
            navigator().say("Account unblocked");
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        refresh();
        return;
    }
    FollowHelper::toggle(app, navigator(), userId);
    refresh();
}

void ProfileScreen::onSecondary()
{
    if (isOwn())
    {
        if (pendingCount() > 0)
        {
            navigator().push(new FollowRequestsScreen(app));
        }
        else
        {
            navigator().push(new InsightsScreen(app, userId));
        }
        return;
    }
    Links::openChat(app, navigator(), userId);
}

void ProfileScreen::openCount(int index)
{
    if (index == 0)
    {
        return;
    }
    if (!showsContent())
    {
        navigator().say("These lists are not available");
        return;
    }
    bool followers = false;
    if (index == 1)
    {
        followers = true;
    }
    navigator().push(new PeopleListScreen(app, userId, followers));
}

void ProfileScreen::handleTaps(float top)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    if (unavailable())
    {
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        if (Viewport::over(countRect(top, i)))
        {
            openCount(i);
            return;
        }
    }
    if (handleHighlightTap(top))
    {
        return;
    }
    if (isOwn())
    {
        for (int i = 0; i < 2; i++)
        {
            if (i != activeTab && Viewport::over(tabRect(top, i)))
            {
                activeTab = i;
                dirty = true;
                return;
            }
        }
    }
    if (showingSaved())
    {
        for (int i = 0; i < collectionIds.count(); i++)
        {
            Rectangle row = Rectangle{ 0.0f, top + gridOff + i * savedRowHeight(), area.width, savedRowHeight() };
            if (Viewport::over(row))
            {
                navigator().push(new CollectionScreen(app, collectionIds[i]));
                return;
            }
        }
        return;
    }
    for (int i = 0; i < tiles.count(); i++)
    {
        float x = (i % 3) * (tileSize + 1.0f);
        float y = top + gridOff + (i / 3) * (tileSize + 1.0f);
        if (Viewport::over(Rectangle{ x, y, tileSize, tileSize }))
        {
            Links::openPost(app, navigator(), tiles[i]->getPostId());
            return;
        }
    }
}

void ProfileScreen::doBlock()
{
    try
    {
        app.actions.block(app.currentId(), userId);
        navigator().say("Account blocked");
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
    refresh();
}

void ProfileScreen::handleMenuClick()
{
    Rectangle box = menuRect();
    menuOpen = false;
    if (!Viewport::over(box))
    {
        return;
    }
    int row = static_cast<int>((Viewport::mouse().y - box.y) / menuRow);
    int me = app.currentId();
    try
    {
        if (row == 0)
        {
            navigator().ask("Block account", "They will not be able to see you or your posts, and you will stop following each other.", askBlock, "Block", "Cancel");
        }
        else if (row == 1)
        {
            if (app.relations.has(me, userId, RelationMute))
            {
                app.actions.unmute(me, userId);
                navigator().say("Unmuted");
            }
            else
            {
                app.actions.mute(me, userId);
                navigator().say("Muted. Their posts are hidden from your feed");
            }
        }
        else if (row == 2)
        {
            if (app.relations.has(me, userId, RelationRestrict))
            {
                app.actions.unrestrict(me, userId);
                navigator().say("Restriction removed");
            }
            else
            {
                app.actions.restrict(me, userId);
                navigator().say("Restricted. Their comments are hidden from others");
            }
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void ProfileScreen::updateContent()
{
    if (findUser() == nullptr)
    {
        navigator().pop();
        return;
    }
    int answer = navigator().takeAnswer(askBlock);
    if (answer == 1)
    {
        doBlock();
    }
    if (app.posts.count() != knownPostCount || app.groups.savedVersion() != knownSaved || app.posts.flagStamp() != knownFlags || app.stories.changeStamp() != knownStories)
    {
        refresh();
    }
    if (layoutWidth != area.width || dirty)
    {
        relayout();
    }

    if (asTab)
    {
        gearButton.setBounds(Rectangle{ area.width - 52.0f, area.y, 44.0f, 44.0f });
        gearButton.update();
        if (gearButton.wasClicked())
        {
            navigator().push(new SettingsScreen(app));
            return;
        }
    }

    scroll.update();
    Rectangle view = scroll.getBounds();
    float top = view.y - scroll.scrollY();

    if (menuOpen && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        handleMenuClick();
        return;
    }

    placeButtons(top);
    scroll.beginInput();
    primaryButton.update();
    secondaryButton.update();
    moreButton.update();
    handleTaps(top);
    scroll.endInput();

    if (primaryButton.wasClicked())
    {
        onPrimary();
        return;
    }
    if (secondaryButton.wasClicked())
    {
        onSecondary();
        return;
    }
    if (moreButton.wasClicked())
    {
        menuOpen = !menuOpen;
    }
}

void ProfileScreen::drawHeader(const Account& user, float top) const
{
    Theme& theme = Theme::get();
    float width = area.width;

    Avatar face(app.images);
    face.setBounds(Rectangle{ 16.0f, top + 16.0f, 80.0f, 80.0f });
    face.setSource(user.getAvatarName(), user.getDisplayName());
    face.setMaskColor(theme.background);
    face.draw();

    std::string numbers[3] = { std::to_string(postTotal), std::to_string(app.users.followerCount(userId)), std::to_string(app.users.followingCount(userId)) };
    const char* labels[3] = { "Posts", "Followers", "Following" };
    for (int i = 0; i < 3; i++)
    {
        Rectangle box = countRect(top, i);
        Painter::textCentered(numbers[i], Rectangle{ box.x, box.y, box.width, 26.0f }, 20.0f, theme.text);
        Painter::textCentered(labels[i], Rectangle{ box.x, box.y + 26.0f, box.width, 20.0f }, 13.0f, theme.subtext);
    }

    Painter::text(Painter::fitted(user.getDisplayName(), 20.0f, width - 32.0f), 16.0f, top + 106.0f, 20.0f, theme.text);
    std::string info = user.getBadge() + " - @" + user.getUsername();
    if (streakDays > 0)
    {
        info = info + " - " + std::to_string(streakDays) + " day streak";
    }
    Painter::text(Painter::fitted(info, 14.0f, width - 32.0f), 16.0f, top + 132.0f, 14.0f, theme.subtext);
    if (!user.getBio().empty())
    {
        RichText::draw(user.getBio(), 16.0f, top + 156.0f, width - 32.0f, 15.0f, 3.0f, theme.text, theme.accent);
    }

    primaryButton.draw();
    secondaryButton.draw();
    moreButton.draw();
    drawHighlights(top);

    float tabsY = top + tabsOff;
    DrawRectangle(0, static_cast<int>(tabsY), static_cast<int>(width), 1, theme.border);
    if (!isOwn())
    {
        Painter::textCentered("Posts", Rectangle{ 0.0f, tabsY, width, 38.0f }, 16.0f, theme.text);
        DrawRectangle(static_cast<int>(width / 2.0f - 30.0f), static_cast<int>(tabsY + 37.0f), 60, 2, theme.accent);
        return;
    }
    const char* names[2] = { "Posts", "Saved" };
    for (int i = 0; i < 2; i++)
    {
        Rectangle box = tabRect(top, i);
        Color ink = theme.subtext;
        if (i == activeTab)
        {
            ink = theme.text;
            DrawRectangle(static_cast<int>(box.x + box.width / 2.0f - 30.0f), static_cast<int>(tabsY + 37.0f), 60, 2, theme.accent);
        }
        Painter::textCentered(names[i], box, 16.0f, ink);
    }
}

void ProfileScreen::drawSaved(float top) const
{
    Theme& theme = Theme::get();
    if (collectionIds.isEmpty())
    {
        float y = top + gridOff + 40.0f;
        Painter::textCentered("Nothing saved yet", Rectangle{ 0.0f, y, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Tap the bookmark on a post to save it", Rectangle{ 0.0f, y + 28.0f, area.width, 20.0f }, 14.0f, theme.subtext);
        return;
    }
    for (int i = 0; i < collectionIds.count(); i++)
    {
        Collection* collection = app.groups.findCollection(collectionIds[i]);
        if (collection == nullptr)
        {
            continue;
        }
        float y = top + gridOff + i * savedRowHeight();
        Vector2 center = Vector2{ 36.0f, y + savedRowHeight() / 2.0f };
        DrawCircleV(center, 20.0f, Fade(theme.accent, 0.15f));
        Painter::icon("bookmark", Rectangle{ center.x - 11.0f, center.y - 11.0f, 22.0f, 22.0f }, theme.accent);
        Painter::text(Painter::fitted(collection->getName(), 17.0f, area.width - 120.0f), 70.0f, y + 12.0f, 17.0f, theme.text);
        std::string line = std::to_string(collection->postCount()) + " posts";
        if (collection->postCount() == 1)
        {
            line = "1 post";
        }
        Painter::text(line, 70.0f, y + 34.0f, 13.0f, theme.subtext);
        Painter::icon("forward", Rectangle{ area.width - 40.0f, y + 20.0f, 20.0f, 20.0f }, theme.subtext);
        DrawRectangle(70, static_cast<int>(y + savedRowHeight()) - 1, static_cast<int>(area.width) - 70, 1, theme.border);
    }
}

void ProfileScreen::drawMenu() const
{
    Theme& theme = Theme::get();
    Rectangle box = menuRect();
    Painter::roundOutline(box, 10.0f, theme.border, theme.surface, 1.0f);

    int me = app.currentId();
    std::string muteText = "Mute";
    if (app.relations.has(me, userId, RelationMute))
    {
        muteText = "Unmute";
    }
    std::string restrictText = "Restrict";
    if (app.relations.has(me, userId, RelationRestrict))
    {
        restrictText = "Unrestrict";
    }
    std::string texts[3] = { "Block", muteText, restrictText };
    for (int i = 0; i < 3; i++)
    {
        Rectangle row = Rectangle{ box.x, box.y + i * menuRow, box.width, menuRow };
        Color ink = theme.text;
        if (i == 0)
        {
            ink = theme.danger;
        }
        Painter::text(texts[i], row.x + 16.0f, row.y + 14.0f, 16.0f, ink);
    }
}

void ProfileScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Account* user = findUser();
    if (user == nullptr)
    {
        return;
    }

    if (asTab)
    {
        DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
        DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
        Painter::text("@" + user->getUsername(), 16.0f, area.y + 11.0f, 20.0f, theme.text);
        gearButton.draw();
    }

    Rectangle view = scroll.getBounds();
    float top = view.y - scroll.scrollY();

    scroll.beginClip();
    if (unavailable())
    {
        Painter::textCentered("This account is not available", Rectangle{ 0.0f, top + 80.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
    else
    {
        drawHeader(*user, top);
        if (showingSaved())
        {
            drawSaved(top);
        }
        else if (tiles.isEmpty())
        {
            std::string message = "No posts yet";
            std::string hint = "";
            if (blockedByMe())
            {
                message = "You blocked this account";
                hint = "Unblock them to see their posts";
            }
            else if (!showsContent())
            {
                message = "This account is private";
                hint = "Follow to see their posts";
            }
            float y = top + gridOff + 40.0f;
            Painter::textCentered(message, Rectangle{ 0.0f, y, area.width, 24.0f }, 18.0f, theme.text);
            Painter::textCentered(hint, Rectangle{ 0.0f, y + 28.0f, area.width, 20.0f }, 14.0f, theme.subtext);
        }
        if (!showingSaved())
        {
            for (int i = 0; i < tiles.count(); i++)
            {
                float x = (i % 3) * (tileSize + 1.0f);
                float y = top + gridOff + (i / 3) * (tileSize + 1.0f);
                tiles[i]->drawTile(Rectangle{ x, y, tileSize, tileSize });
                if (app.posts.isPinned(tiles[i]->getPostId()))
                {
                    Vector2 corner = Vector2{ x + tileSize - 16.0f, y + 16.0f };
                    DrawCircleV(corner, 12.0f, Fade(BLACK, 0.55f));
                    Painter::icon("pin", Rectangle{ corner.x - 8.0f, corner.y - 8.0f, 16.0f, 16.0f }, WHITE);
                }
            }
        }
    }
    scroll.endClip();
    scroll.draw();

    if (menuOpen)
    {
        drawMenu();
    }
}
