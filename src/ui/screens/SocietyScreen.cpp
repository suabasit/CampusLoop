#include "ui/screens/SocietyScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/screens/GroupMembersScreen.h"
#include "ui/widgets/Avatar.h"
#include "ui/FollowHelper.h"
#include "ui/Painter.h"
#include "ui/RichText.h"
#include "ui/Viewport.h"
#include "services/NewestOrder.h"
#include "models/Society.h"
#include "models/EventPost.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float buttonHeight = 38.0f;
    const int maxCommittee = 6;
    const float eventCardHeight = 96.0f;

    std::string titleFor(AppContext& context, int id)
    {
        Account* society = context.users.findById(id);
        if (society == nullptr)
        {
            return "Society";
        }
        return society->getDisplayName();
    }
}

SocietyScreen::SocietyScreen(AppContext& context, int id)
    : Screen(context, titleFor(context, id)), societyId(id), groupId(0),
    joinButton("Join society", ButtonFilled), membersButton("Members", ButtonOutline), followButton("Follow", ButtonOutline),
    knownPostCount(-1), knownMembers(-1), layoutWidth(-1.0f), descHeight(0.0f),
    buttonsOff(0.0f), committeeOff(0.0f), gridOff(0.0f), eventOff(0.0f), nextEventId(0), dirty(true)
{
}

Group* SocietyScreen::findGroup() const
{
    return app.groups.findById(groupId);
}

bool SocietyScreen::isOwnPage() const
{
    return societyId == app.currentId();
}

void SocietyScreen::onShow()
{
    Account* society = app.users.findById(societyId);
    if (society == nullptr)
    {
        return;
    }
    Group* group = app.groups.societyGroupFor(societyId, society->getDisplayName());
    groupId = group->getId();
    rebuild();
}

void SocietyScreen::rebuild()
{
    committee.clear();
    grid.clear();
    nextEventId = 0;
    Group* group = findGroup();
    if (group == nullptr)
    {
        return;
    }
    for (int i = 0; i < group->memberCount() && committee.count() < maxCommittee; i++)
    {
        if (group->roleAt(i) == RoleCodeModerator)
        {
            committee.add(group->memberIdAt(i));
        }
    }

    int me = app.currentId();
    List<Post*> all;
    app.posts.collectByAuthor(societyId, all);
    List<Post*> shown;
    for (int i = 0; i < all.count(); i++)
    {
        if (app.rules.canSeePost(me, *all[i]) && !app.rules.isGroupPost(*all[i]))
        {
            shown.add(all[i]);
        }
    }
    NewestOrder newest;
    newest.apply(shown);
    grid.fill(app, navigator(), shown);

    EventPost* soonest = nullptr;
    for (int i = 0; i < shown.count(); i++)
    {
        EventPost* event = dynamic_cast<EventPost*>(shown[i]);
        if (event == nullptr || event->hasEnded())
        {
            continue;
        }
        if (soonest == nullptr || event->getStartsAt() < soonest->getStartsAt())
        {
            soonest = event;
        }
    }
    if (soonest != nullptr)
    {
        nextEventId = soonest->getId();
    }

    knownPostCount = app.posts.count();
    knownMembers = group->memberCount();
    dirty = true;
}

void SocietyScreen::relayout()
{
    layoutWidth = area.width;
    descHeight = 0.0f;
    Account* society = app.users.findById(societyId);
    if (society != nullptr && society->getTypeTag() == TypeSociety)
    {
        Society* page = static_cast<Society*>(society);
        if (!page->getDescription().empty())
        {
            descHeight = RichText::height(page->getDescription(), area.width - 32.0f, 15.0f, 3.0f) + 8.0f;
        }
    }
    buttonsOff = 112.0f + descHeight + 8.0f;
    committeeOff = buttonsOff + buttonHeight + 16.0f;
    float committeeHeight = 24.0f + 72.0f;
    eventOff = committeeOff + committeeHeight + 8.0f;
    gridOff = committeeOff + committeeHeight + 36.0f;
    if (nextEventId != 0)
    {
        gridOff = gridOff + eventCardHeight + 32.0f;
    }

    float gridHeight = 120.0f;
    if (grid.count() > 0)
    {
        gridHeight = grid.height(area.width);
    }
    scroll.setContentHeight(gridOff + gridHeight + 24.0f);
    dirty = false;
}

void SocietyScreen::placeButtons(float top)
{
    float avail = area.width - 32.0f;
    float y = top + buttonsOff;
    Group* group = findGroup();
    bool own = isOwnPage();

    joinButton.setVisible(!own);
    followButton.setVisible(!own);
    membersButton.setVisible(true);

    if (own)
    {
        membersButton.setBounds(Rectangle{ 16.0f, y, avail, buttonHeight });
        return;
    }

    float each = (avail - 16.0f) / 3.0f;
    bool member = false;
    if (group != nullptr)
    {
        member = group->isMember(app.currentId());
    }
    if (member)
    {
        joinButton.setLabel("Leave");
        joinButton.setStyle(ButtonOutline);
    }
    else
    {
        joinButton.setLabel("Join society");
        joinButton.setStyle(ButtonFilled);
    }
    joinButton.setBounds(Rectangle{ 16.0f, y, each, buttonHeight });
    membersButton.setBounds(Rectangle{ 16.0f + each + 8.0f, y, each, buttonHeight });

    std::string label = FollowHelper::labelFor(app, societyId);
    followButton.setLabel(label);
    if (label == "Follow")
    {
        followButton.setStyle(ButtonFilled);
    }
    else
    {
        followButton.setStyle(ButtonOutline);
    }
    followButton.setBounds(Rectangle{ 16.0f + (each + 8.0f) * 2.0f, y, each, buttonHeight });
}

void SocietyScreen::onJoin()
{
    Group* group = findGroup();
    if (group == nullptr)
    {
        return;
    }
    int me = app.currentId();
    try
    {
        if (group->isMember(me))
        {
            app.actions.leaveGroup(me, groupId);
            navigator().say("You left the society");
        }
        else
        {
            app.actions.joinSociety(me, societyId);
            navigator().say("Welcome to the society");
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
    rebuild();
}

Rectangle SocietyScreen::eventRect(float top) const
{
    return Rectangle{ 16.0f, top + eventOff + 24.0f, area.width - 32.0f, eventCardHeight };
}

void SocietyScreen::handleTaps(float top)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    if (nextEventId != 0 && Viewport::over(eventRect(top)))
    {
        Links::openPost(app, navigator(), nextEventId);
        return;
    }
    for (int i = 0; i < committee.count(); i++)
    {
        Rectangle box = Rectangle{ 16.0f + i * 64.0f, top + committeeOff + 24.0f, 60.0f, 68.0f };
        if (Viewport::over(box))
        {
            Links::openProfile(app, navigator(), committee[i]);
            return;
        }
    }
    int id = grid.hit(top + gridOff, area.width);
    if (id != 0)
    {
        Links::openPost(app, navigator(), id);
    }
}

void SocietyScreen::updateContent()
{
    Group* group = findGroup();
    if (app.users.findById(societyId) == nullptr || group == nullptr)
    {
        navigator().pop();
        return;
    }
    if (!app.rules.canSeePerson(app.currentId(), societyId))
    {
        navigator().say("This society is not available");
        navigator().pop();
        return;
    }
    if (app.posts.count() != knownPostCount || group->memberCount() != knownMembers)
    {
        rebuild();
    }
    if (dirty || layoutWidth != area.width)
    {
        relayout();
    }

    scroll.setBounds(area);
    scroll.update();
    float top = area.y - scroll.scrollY();
    placeButtons(top);

    scroll.beginInput();
    joinButton.update();
    membersButton.update();
    followButton.update();
    handleTaps(top);
    scroll.endInput();

    if (joinButton.wasClicked())
    {
        onJoin();
        return;
    }
    if (membersButton.wasClicked())
    {
        navigator().push(new GroupMembersScreen(app, groupId));
        return;
    }
    if (followButton.wasClicked())
    {
        FollowHelper::toggle(app, navigator(), societyId);
    }
}

void SocietyScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Account* society = app.users.findById(societyId);
    Group* group = findGroup();
    if (society == nullptr || group == nullptr)
    {
        return;
    }
    float top = area.y - scroll.scrollY();
    float width = area.width;

    scroll.beginClip();
    Avatar face(app.images);
    face.setBounds(Rectangle{ 16.0f, top + 16.0f, 80.0f, 80.0f });
    face.setSource(society->getAvatarName(), society->getDisplayName());
    face.setMaskColor(theme.background);
    face.draw();

    Painter::text(Painter::fitted(society->getDisplayName(), 22.0f, width - 128.0f), 112.0f, top + 24.0f, 22.0f, theme.text);
    std::string members = std::to_string(group->joinedCount()) + " members";
    if (group->joinedCount() == 1)
    {
        members = "1 member";
    }
    Painter::text("Society account - " + members, 112.0f, top + 54.0f, 14.0f, theme.subtext);
    Painter::text("@" + society->getUsername(), 112.0f, top + 74.0f, 14.0f, theme.subtext);

    if (society->getTypeTag() == TypeSociety)
    {
        Society* page = static_cast<Society*>(society);
        if (!page->getDescription().empty())
        {
            RichText::draw(page->getDescription(), 16.0f, top + 112.0f, width - 32.0f, 15.0f, 3.0f, theme.text, theme.accent);
        }
    }

    joinButton.draw();
    membersButton.draw();
    followButton.draw();

    Painter::text("COMMITTEE", 16.0f, top + committeeOff + 2.0f, 13.0f, theme.subtext);
    if (committee.isEmpty())
    {
        Painter::text("No committee members yet", 16.0f, top + committeeOff + 36.0f, 15.0f, theme.subtext);
    }
    for (int i = 0; i < committee.count(); i++)
    {
        Account* person = app.users.findById(committee[i]);
        if (person == nullptr)
        {
            continue;
        }
        float x = 16.0f + i * 64.0f;
        Avatar small(app.images);
        small.setBounds(Rectangle{ x + 8.0f, top + committeeOff + 24.0f, 44.0f, 44.0f });
        small.setSource(person->getAvatarName(), person->getDisplayName());
        small.setMaskColor(theme.background);
        small.draw();
        std::string shortName = Painter::fitted(person->getDisplayName(), 11.0f, 60.0f);
        float shortWidth = Painter::width(shortName, 11.0f);
        Painter::text(shortName, x + 30.0f - shortWidth / 2.0f, top + committeeOff + 74.0f, 11.0f, theme.text);
    }

    EventPost* next = dynamic_cast<EventPost*>(app.posts.findById(nextEventId));
    if (next != nullptr)
    {
        Painter::text("NEXT EVENT", 16.0f, top + eventOff + 2.0f, 13.0f, theme.subtext);
        Rectangle card = eventRect(top);
        Painter::roundRect(card, 12.0f, Fade(theme.accent, 0.10f));
        Painter::icon("calendar", Rectangle{ card.x + 14.0f, card.y + 14.0f, 22.0f, 22.0f }, theme.accent);
        Painter::text(Painter::fitted(next->getTitle(), 18.0f, card.width - 60.0f), card.x + 46.0f, card.y + 14.0f, 18.0f, theme.text);
        std::string when = next->getStartsAt().toDateString() + " at " + next->getStartsAt().toClockString();
        Painter::text(Painter::fitted(when, 14.0f, card.width - 60.0f), card.x + 46.0f, card.y + 40.0f, 14.0f, theme.text);
        std::string going = std::to_string(next->countFor(RsvpGoing)) + " going - " + next->getVenue();
        Painter::text(Painter::fitted(going, 14.0f, card.width - 60.0f), card.x + 46.0f, card.y + 62.0f, 14.0f, theme.subtext);
    }

    float labelY = top + gridOff - 30.0f;
    DrawRectangle(0, static_cast<int>(labelY), static_cast<int>(width), 1, theme.border);
    Painter::textCentered("Posts", Rectangle{ 0.0f, labelY, width, 30.0f }, 16.0f, theme.text);

    if (grid.count() == 0)
    {
        Painter::textCentered("No posts yet", Rectangle{ 0.0f, top + gridOff + 40.0f, width, 24.0f }, 18.0f, theme.subtext);
    }
    grid.draw(top + gridOff, width);
    scroll.endClip();
    scroll.draw();
}