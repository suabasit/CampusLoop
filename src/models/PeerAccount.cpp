#include "models/PeerAccount.h"
#include "core/BinaryIO.h"

PeerAccount::PeerAccount()
    : Account(), remoteUsername("")
{
}

PeerAccount::PeerAccount(const std::string& username, const std::string& displayName, const std::string& password, const std::string& remoteName)
    : Account(username, displayName, password), remoteUsername(remoteName)
{
}

const std::string& PeerAccount::getRemoteUsername() const
{
    return remoteUsername;
}

unsigned char PeerAccount::getTypeTag() const
{
    return TypePeer;
}

std::string PeerAccount::getTypeName() const
{
    return "Remote";
}

std::string PeerAccount::getBadge() const
{
    return "Other computer";
}

std::string PeerAccount::getIdentifier() const
{
    return "@" + remoteUsername + " on another computer";
}

void PeerAccount::write(std::ostream& out) const
{
    Account::write(out);
    BinaryIO::writeString(out, remoteUsername);
}

void PeerAccount::read(std::istream& in)
{
    Account::read(in);
    remoteUsername = BinaryIO::readString(in);
}
