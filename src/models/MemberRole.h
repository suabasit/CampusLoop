#pragma once
#include "models/Role.h"

class MemberRole : public Role
{
public:
    int code() const override;
    std::string name() const override;
};