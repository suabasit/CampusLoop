#pragma once
#include "models/Account.h"

class Admin : public Account
{
public:
    Admin();
    Admin(const std::string& username, const std::string& displayName, const std::string& password);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;

    bool canPostNotice() const override;
    bool canDeleteAnyPost() const override;
    bool canViewReports() const override;
};