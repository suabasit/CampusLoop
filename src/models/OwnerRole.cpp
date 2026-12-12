#include "models/OwnerRole.h"

int OwnerRole::code() const
{
    return RoleCodeOwner;
}

std::string OwnerRole::name() const
{
    return "Owner";
}

bool OwnerRole::canInvite() const
{
    return true;
}

bool OwnerRole::canRemovePosts() const
{
    return true;
}

bool OwnerRole::canChangeRoles() const
{
    return true;
}

bool OwnerRole::canRemove(const Role& target) const
{
    return target.code() != RoleCodeOwner;
}