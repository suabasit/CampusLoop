#include "models/Account.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/Hasher.h"
#include "core/PasswordHasher.h"
#include <cctype>

int Account::nextId = 1;

Account::Account()
    : id(0), username(""), displayName(""), passwordHash(""), salt(""),
    bio(""), avatarName(""), privateAccount(false), createdAt(Time::now())
{
}

Account::Account(const std::string& newUsername, const std::string& newDisplayName, const std::string& password)
    : id(0), username(""), displayName(""), passwordHash(""), salt(""),
    bio(""), avatarName(""), privateAccount(false), createdAt(Time::now())
{
    std::string cleaned = toLower(newUsername);
    checkUsername(cleaned);
    setDisplayName(newDisplayName);
    if (password.length() < 6)
    {
        throw ValidationException("Password must be at least 6 characters");
    }

    id = nextId;
    nextId++;
    username = cleaned;
    salt = std::to_string(id) + "-" + std::to_string(createdAt.getSeconds());
    setPassword(password);
}

Account::~Account()
{
}

std::string Account::toLower(const std::string& text)
{
    std::string result = text;
    for (size_t i = 0; i < result.length(); i++)
    {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

void Account::checkUsername(const std::string& name)
{
    if (name.empty())
    {
        throw ValidationException("Username cannot be empty");
    }
    if (name.length() < 3)
    {
        throw ValidationException("Username must be at least 3 characters");
    }
    if (name.length() > 20)
    {
        throw ValidationException("Username must be at most 20 characters");
    }
    for (size_t i = 0; i < name.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(name[i]);
        if (!std::isalnum(c) && c != '_' && c != '.')
        {
            throw ValidationException("Username can only use letters, digits, _ and .");
        }
    }
}

int Account::peekNextId()
{
    return nextId;
}

void Account::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Account::getId() const
{
    return id;
}

const std::string& Account::getUsername() const
{
    return username;
}

const std::string& Account::getDisplayName() const
{
    return displayName;
}

const std::string& Account::getBio() const
{
    return bio;
}

const std::string& Account::getAvatarName() const
{
    return avatarName;
}

bool Account::isPrivate() const
{
    return privateAccount;
}

const Time& Account::getCreatedAt() const
{
    return createdAt;
}

void Account::setDisplayName(const std::string& value)
{
    bool hasLetter = false;
    for (size_t i = 0; i < value.length(); i++)
    {
        if (value[i] != ' ')
        {
            hasLetter = true;
        }
    }
    if (!hasLetter)
    {
        throw ValidationException("Display name cannot be empty");
    }
    if (value.length() > 30)
    {
        throw ValidationException("Display name must be at most 30 characters");
    }
    displayName = value;
}

void Account::setBio(const std::string& value)
{
    if (value.length() > 150)
    {
        throw ValidationException("Bio must be at most 150 characters");
    }
    bio = value;
}

void Account::setAvatarName(const std::string& value)
{
    if (value.length() > 100)
    {
        throw ValidationException("Avatar file name is too long");
    }
    avatarName = value;
}

void Account::setPrivate(bool value)
{
    privateAccount = value;
}

void Account::setPassword(const std::string& password)
{
    if (password.length() < 6)
    {
        throw ValidationException("Password must be at least 6 characters");
    }
    passwordHash = PasswordHasher::hash(password);
}

bool Account::checkPassword(const std::string& password) const
{
    if (PasswordHasher::isStrong(passwordHash))
    {
        return PasswordHasher::verify(passwordHash, password);
    }
    return Hasher::hash(password, salt) == passwordHash;
}

bool Account::needsPasswordUpgrade() const
{
    return PasswordHasher::needsRehash(passwordHash);
}

bool Account::hasStrongPassword() const
{
    return PasswordHasher::isStrong(passwordHash);
}

bool Account::canBeSeenBy(int viewerId, bool approvedFollower) const
{
    if (!privateAccount)
    {
        return true;
    }
    if (viewerId == id)
    {
        return true;
    }
    return approvedFollower;
}

bool Account::canPostNotice() const
{
    return false;
}

bool Account::canDeleteAnyPost() const
{
    return false;
}

bool Account::canViewReports() const
{
    return false;
}

void Account::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeString(out, username);
    BinaryIO::writeString(out, displayName);
    BinaryIO::writeString(out, passwordHash);
    BinaryIO::writeString(out, salt);
    BinaryIO::writeString(out, bio);
    BinaryIO::writeString(out, avatarName);
    BinaryIO::writeBool(out, privateAccount);
    BinaryIO::writeLong(out, createdAt.getSeconds());
}

void Account::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    std::string storedName = BinaryIO::readString(in);
    checkUsername(storedName);
    username = storedName;
    setDisplayName(BinaryIO::readString(in));
    passwordHash = BinaryIO::readString(in);
    salt = BinaryIO::readString(in);
    setBio(BinaryIO::readString(in));
    setAvatarName(BinaryIO::readString(in));
    privateAccount = BinaryIO::readBool(in);
    createdAt = Time(BinaryIO::readLong(in));

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}

std::string Account::getIdentifier() const
{
    return "-";
}

std::ostream& operator<<(std::ostream& out, const Account& account)
{
    out << account.getUsername() << " " << account.getIdentifier() << " " << account.getId();
    return out;
}