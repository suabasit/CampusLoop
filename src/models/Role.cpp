#include "models/Role.h"
#include "models/MemberRole.h"
#include "models/ModeratorRole.h"
#include "models/OwnerRole.h"

Role::~Role()
{
}

bool Role::canPost() const
{
    return true;
}

bool Role::canInvite() const
{
    return false;
}

bool Role::canRemovePosts() const
{
    return false;
}

bool Role::canChangeRoles() const
{
    return false;
}

bool Role::canRemove(const Role& target) const
{
    return false;
}

const Role& Role::forCode(int code)
{
    static MemberRole member;
    static ModeratorRole moderator;
    static OwnerRole owner;
    if (code == RoleCodeOwner)
    {
        return owner;
    }
    if (code == RoleCodeModerator)
    {
        return moderator;
    }
    return member;
}