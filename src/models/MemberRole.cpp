#include "models/MemberRole.h"

int MemberRole::code() const
{
    return RoleCodeMember;
}

std::string MemberRole::name() const
{
    return "Member";
}