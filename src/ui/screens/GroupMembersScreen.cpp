#include "ui/screens/GroupMembersScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/Group.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float rowHeight = 64.0f;
    const float stripHeight = 56.0f;
}

GroupMembersScreen::GroupMembersScreen(AppContext& context, int id)
    : Screen(context, "Members"), groupId(id), addButton("Add", ButtonFilled), knownCount(-1)
{
    addBox.setPlaceholder("Add by username");
    addBox.setMaxLength(20);
}

Group* GroupMembersScreen::findGroup() const
{
    return app.groups.findById(groupId);
}

float GroupMembersScreen::stripH() const
{
    Group* group = findGroup();
    if (group == nullptr)
    {
        return 0.0f;
    }
    int code = group->roleOf(app.currentId());
    if (code >= 0 && Role::forCode(code).canInvite())
    {
        return stripHeight;
    }
    return 0.0f;
}

GroupMembersScreen::RowInfo GroupMembersScreen::infoFor(int userId) const
{
    RowInfo info;
    info.roleCode = RoleCodeMember;
    info.canRemove = false;
    info.canChange = false;
    Group* group = findGroup();
    if (group == nullptr)
    {
        return info;
    }
    int me = app.currentId();
    int myCode = group->roleOf(me);
    int targetCode = group->roleOf(userId);
    if (targetCode >= 0)
    {
        info.roleCode = targetCode;
    }
    if (myCode < 0 || targetCode < 0 || userId == me)
    {
        return info;
    }
    const Role& mine = Role::forCode(myCode);
    info.canRemove = mine.canRemove(Role::forCode(targetCode));
    info.canChange = mine.canChangeRoles() && targetCode != RoleCodeOwner;
    return info;
}

Rectangle GroupMembersScreen::removeRect(float y) const
{
    return Rectangle{ area.width - 12.0f - 70.0f, y + 16.0f, 70.0f, 32.0f };
}

Rectangle GroupMembersScreen::roleRect(float y) const
{
    return Rectangle{ area.width - 12.0f - 70.0f - 6.0f - 80.0f, y + 16.0f, 80.0f, 32.0f };
}

void GroupMembersScreen::onShow()
{
    rebuild();
}

void GroupMembersScreen::onResize()
{
    float strip = stripH();
    addBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f - 8.0f - 76.0f, 40.0f });
    addButton.setBounds(Rectangle{ area.width - 12.0f - 76.0f, area.y + 8.0f, 76.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + strip, area.width, area.height - strip });
}

void GroupMembersScreen::rebuild()
{
    ids.clear();
    Group* group = findGroup();
    if (group == nullptr)
    {
        return;
    }
    for (int i = 0; i < group->memberCount(); i++)
    {
        int id = group->memberIdAt(i);
        if (app.users.findById(id) != nullptr)
        {
            ids.add(id);
        }
    }
    knownCount = group->memberCount();
}

void GroupMembersScreen::addMemberNow()
{
    try
    {
        app.actions.addGroupMember(app.currentId(), groupId, addBox.getText());
        addBox.clear();
        navigator().say("Member added");
        rebuild();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void GroupMembersScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    int me = app.currentId();
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        int id = ids[i];
        RowInfo info = infoFor(id);
        try
        {
            if (info.canRemove && Viewport::over(removeRect(y)))
            {
                app.actions.removeGroupMember(me, groupId, id);
                rebuild();
                return;
            }
            if (info.canChange && Viewport::over(roleRect(y)))
            {
                int newCode = RoleCodeModerator;
                if (info.roleCode == RoleCodeModerator)
                {
                    newCode = RoleCodeMember;
                }
                app.actions.setGroupRole(me, groupId, id, newCode);
                rebuild();
                return;
            }
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
            rebuild();
            return;
        }
        if (Viewport::over(Rectangle{ 0.0f, y, area.width, rowHeight }))
        {
            Links::openProfile(app, navigator(), id);
            return;
        }
        y = y + rowHeight;
    }
}

void GroupMembersScreen::updateContent()
{
    Group* group = findGroup();
    if (group == nullptr || !group->isMember(app.currentId()))
    {
        navigator().pop();
        return;
    }
    if (group->memberCount() != knownCount)
    {
        rebuild();
    }

    if (stripH() > 0.0f)
    {
        addBox.update();
        addButton.update();
        if (addButton.wasClicked() || addBox.wasSubmitted())
        {
            addMemberNow();
            return;
        }
    }

    scroll.setContentHeight(ids.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void GroupMembersScreen::drawContent() const
{
    Theme& theme = Theme::get();
    float strip = stripH();
    if (strip > 0.0f)
    {
        DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(strip), theme.surface);
        DrawRectangle(0, static_cast<int>(area.y + strip) - 1, static_cast<int>(area.width), 1, theme.border);
        addBox.draw();
        addButton.draw();
    }

    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        Account* person = app.users.findById(ids[i]);
        if (person != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            RowInfo info = infoFor(ids[i]);
            float room = area.width - 68.0f - 12.0f;
            if (info.canRemove)
            {
                room = room - 76.0f;
            }
            if (info.canChange)
            {
                room = room - 86.0f;
            }

            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 10.0f, 44.0f, 44.0f });
            face.setSource(person->getAvatarName(), person->getDisplayName());
            face.setMaskColor(theme.background);
            face.draw();
            Painter::text(Painter::fitted(person->getDisplayName(), 16.0f, room, true), 68.0f, y + 12.0f, 16.0f, theme.text, true);
            std::string role = Role::forCode(info.roleCode).name();
            Painter::text(Painter::fitted("@" + person->getUsername() + " - " + role, 13.0f, room), 68.0f, y + 34.0f, 13.0f, theme.subtext);

            if (info.canChange)
            {
                Rectangle box = roleRect(y);
                std::string label = "Promote";
                if (info.roleCode == RoleCodeModerator)
                {
                    label = "Demote";
                }
                Painter::roundOutline(box, 8.0f, theme.border, theme.surface, 1.5f);
                Painter::textCentered(label, box, 14.0f, theme.text);
            }
            if (info.canRemove)
            {
                Rectangle box = removeRect(y);
                Painter::roundOutline(box, 8.0f, theme.danger, theme.surface, 1.5f);
                Painter::textCentered("Remove", box, 14.0f, theme.danger);
            }
            DrawRectangle(68, static_cast<int>(y + rowHeight) - 1, static_cast<int>(area.width) - 68, 1, theme.border);
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();
}