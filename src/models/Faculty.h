#pragma once
#include "models/Account.h"

class Faculty : public Account
{
private:
    std::string department;

public:
    Faculty();
    Faculty(const std::string& username, const std::string& displayName, const std::string& password, const std::string& departmentName);

    const std::string& getDepartment() const;
    void setDepartment(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;

    bool canPostNotice() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};