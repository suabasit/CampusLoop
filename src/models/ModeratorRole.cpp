#include "models/ModeratorRole.h"

int ModeratorRole::code() const
{
    return RoleCodeModerator;
}

std::string ModeratorRole::name() const
{
    return "Moderator";
}

bool ModeratorRole::canInvite() const
{
    return true;
}

bool ModeratorRole::canRemovePosts() const
{
    return true;
}

bool ModeratorRole::canRemove(const Role& target) const
{
    return target.code() == RoleCodeMember;
}