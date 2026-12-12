#include "models/Admin.h"

Admin::Admin()
    : Account()
{
}

Admin::Admin(const std::string& username, const std::string& displayName, const std::string& password)
    : Account(username, displayName, password)
{
}

unsigned char Admin::getTypeTag() const
{
    return TypeAdmin;
}

std::string Admin::getTypeName() const
{
    return "Admin";
}

std::string Admin::getBadge() const
{
    return "Admin";
}

bool Admin::canPostNotice() const
{
    return true;
}

bool Admin::canDeleteAnyPost() const
{
    return true;
}

bool Admin::canViewReports() const
{
    return true;
}