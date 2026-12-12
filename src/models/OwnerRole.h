#pragma once
#include "models/Role.h"

class OwnerRole : public Role
{
public:
    int code() const override;
    std::string name() const override;
    bool canInvite() const override;
    bool canRemovePosts() const override;
    bool canChangeRoles() const override;
    bool canRemove(const Role& target) const override;
};