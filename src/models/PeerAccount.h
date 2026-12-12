#pragma once
#include "models/Account.h"

class PeerAccount : public Account
{
private:
    std::string remoteUsername;

public:
    PeerAccount();
    PeerAccount(const std::string& username, const std::string& displayName, const std::string& password, const std::string& remoteName);

    const std::string& getRemoteUsername() const;

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;
    std::string getIdentifier() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
