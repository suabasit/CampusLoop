#include "ui/screens/StudyGroupScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/GroupMembersScreen.h"
#include "ui/Painter.h"
#include "services/NewestOrder.h"
#include "models/Group.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float stripHeight = 48.0f;
    const float composerHeight = 58.0f;
    const int askLeave = 1;
    const int askDelete = 2;

    std::string titleFor(AppContext& context, int id)
    {
        Group* group = context.groups.findById(id);
        if (group == nullptr)
        {
            return "Group";
        }
        return group->getName();
    }
}

StudyGroupScreen::StudyGroupScreen(AppContext& context, int id)
    : Screen(context, titleFor(context, id)), groupId(id), postButton("Post", ButtonFilled),
    membersButton("Members", ButtonOutline), leaveButton("Leave", ButtonOutline),
    knownPostCount(-1), knownGroupPosts(-1), layoutWidth(-1.0f), dirty(true)
{
    postBox.setPlaceholder("Share with the group...");
    postBox.setMaxLength(200);
}

Group* StudyGroupScreen::findGroup() const
{
    return app.groups.findById(groupId);
}

bool StudyGroupScreen::viewerCanPost() const
{
    Group* group = findGroup();
    if (group == nullptr)
    {
        return false;
    }
    int code = group->roleOf(app.currentId());
    if (code < 0)
    {
        return false;
    }
    return Role::forCode(code).canPost();
}

float StudyGroupScreen::composerH() const
{
    if (viewerCanPost())
    {
        return composerHeight;
    }
    return 0.0f;
}

void StudyGroupScreen::onShow()
{
    rebuild();
}

void StudyGroupScreen::onResize()
{
    float composer = composerH();
    membersButton.setBounds(Rectangle{ 12.0f, area.y + 6.0f, 130.0f, 36.0f });
    leaveButton.setBounds(Rectangle{ area.width - 12.0f - 130.0f, area.y + 6.0f, 130.0f, 36.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight - composer });
    float barTop = area.y + area.height - composerHeight;
    postBox.setBounds(Rectangle{ 12.0f, barTop + 9.0f, area.width - 24.0f - 8.0f - 72.0f, 40.0f });
    postButton.setBounds(Rectangle{ area.width - 12.0f - 72.0f, barTop + 9.0f, 72.0f, 40.0f });
}

void StudyGroupScreen::rebuild()
{
    Group* group = findGroup();
    if (group == nullptr)
    {
        return;
    }
    int me = app.currentId();
    List<Post*> shown;
    for (int i = 0; i < group->postCount(); i++)
    {
        Post* post = app.posts.findById(group->postIdAt(i));
        if (post != nullptr && app.rules.canSeePost(me, *post))
        {
            shown.add(post);
        }
    }
    NewestOrder newest;
    newest.apply(shown);
    list.fill(app, navigator(), shown);
    knownPostCount = app.posts.count();
    knownGroupPosts = group->postCount();
    dirty = true;
}

void StudyGroupScreen::postNow()
{
    try
    {
        app.actions.postToGroup(app.currentId(), groupId, postBox.getText());
        postBox.clear();
        scroll.scrollToTop();
        rebuild();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void StudyGroupScreen::updateContent()
{
    Group* group = findGroup();
    int me = app.currentId();
    if (group == nullptr || !group->isMember(me))
    {
        navigator().pop();
        return;
    }

    int leaveAnswer = navigator().takeAnswer(askLeave);
    int deleteAnswer = navigator().takeAnswer(askDelete);
    try
    {
        if (leaveAnswer == 1)
        {
            app.actions.leaveGroup(me, groupId);
            navigator().pop();
            return;
        }
        if (deleteAnswer == 1)
        {
            app.actions.deleteGroup(me, groupId);
            navigator().say("Group deleted");
            navigator().pop();
            return;
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }

    bool owner = group->getOwnerId() == me;
    if (owner)
    {
        leaveButton.setLabel("Delete group");
        leaveButton.setTint(Theme::get().danger);
    }
    else
    {
        leaveButton.setLabel("Leave");
        leaveButton.clearTint();
    }

    if (app.posts.count() != knownPostCount || group->postCount() != knownGroupPosts)
    {
        rebuild();
    }
    if (dirty || layoutWidth != area.width)
    {
        layoutWidth = area.width;
        scroll.setContentHeight(list.measure(area.width));
        dirty = false;
    }

    membersButton.update();
    leaveButton.update();
    if (membersButton.wasClicked())
    {
        navigator().push(new GroupMembersScreen(app, groupId));
        return;
    }
    if (leaveButton.wasClicked())
    {
        if (owner)
        {
            navigator().ask("Delete group", "This removes the group and all of its posts for everyone.", askDelete, "Delete", "Cancel");
        }
        else
        {
            navigator().ask("Leave group", "You will no longer see this group's posts.", askLeave, "Leave", "Cancel");
        }
        return;
    }

    if (viewerCanPost())
    {
        postBox.update();
        postButton.update();
        if (postButton.wasClicked() || postBox.wasSubmitted())
        {
            postNow();
            return;
        }
    }

    scroll.update();
    scroll.beginInput();
    list.update(scroll.getBounds(), scroll.scrollY());
    scroll.endInput();
}

void StudyGroupScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Group* group = findGroup();
    if (group == nullptr)
    {
        return;
    }
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    membersButton.draw();
    leaveButton.draw();
    std::string count = std::to_string(group->memberCount()) + " members";
    float countWidth = Painter::width(count, 14.0f);
    Painter::text(count, (area.width - countWidth) / 2.0f, area.y + 15.0f, 14.0f, theme.subtext);

    scroll.beginClip();
    list.draw(scroll.getBounds(), scroll.scrollY());
    scroll.endClip();
    scroll.draw();

    if (list.count() == 0)
    {
        Painter::textCentered("No posts in this group yet", Rectangle{ 0.0f, area.y + stripHeight + 80.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }

    if (viewerCanPost())
    {
        float barTop = area.y + area.height - composerHeight;
        DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), static_cast<int>(composerHeight), theme.surface);
        DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), 1, theme.border);
        postBox.draw();
        postButton.draw();
    }
}