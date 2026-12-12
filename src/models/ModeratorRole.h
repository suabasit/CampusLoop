#pragma once
#include "models/Role.h"

class ModeratorRole : public Role
{
public:
    int code() const override;
    std::string name() const override;
    bool canInvite() const override;
    bool canRemovePosts() const override;
    bool canRemove(const Role& target) const override;
};