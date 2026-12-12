#pragma once
#include <string>

enum GroupRoleCode
{
    RoleCodeMember = 0,
    RoleCodeModerator = 1,
    RoleCodeOwner = 2
};

class Role
{
public:
    virtual ~Role();

    virtual int code() const = 0;
    virtual std::string name() const = 0;
    virtual bool canPost() const;
    virtual bool canInvite() const;
    virtual bool canRemovePosts() const;
    virtual bool canChangeRoles() const;
    virtual bool canRemove(const Role& target) const;

    static const Role& forCode(int code);
};