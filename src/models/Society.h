#pragma once
#include "models/Account.h"

class Society : public Account
{
private:
    std::string description;

public:
    Society();
    Society(const std::string& username, const std::string& displayName, const std::string& password, const std::string& about);

    const std::string& getDescription() const;
    void setDescription(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;

    bool canPostNotice() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};