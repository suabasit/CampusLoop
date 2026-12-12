#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"

enum AccountType
{
    TypeStudent = 1,
    TypeFaculty = 2,
    TypeSociety = 3,
    TypeAdmin = 4,
    TypeBot = 5,
    TypePeer = 6
};

class Account : public Serializable
{
private:
    static int nextId;

    int id;
    std::string username;
    std::string displayName;
    std::string passwordHash;
    std::string salt;
    std::string bio;
    std::string avatarName;
    bool privateAccount;
    Time createdAt;

    static std::string toLower(const std::string& text);
    static void checkUsername(const std::string& name);

protected:
    Account();
    Account(const std::string& newUsername, const std::string& newDisplayName, const std::string& password);

public:
    virtual ~Account();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    const std::string& getUsername() const;
    const std::string& getDisplayName() const;
    const std::string& getBio() const;
    const std::string& getAvatarName() const;
    bool isPrivate() const;
    const Time& getCreatedAt() const;

    void setDisplayName(const std::string& value);
    void setBio(const std::string& value);
    void setAvatarName(const std::string& value);
    void setPrivate(bool value);
    void setPassword(const std::string& password);

    bool checkPassword(const std::string& password) const;
    bool needsPasswordUpgrade() const;
    bool hasStrongPassword() const;
    bool canBeSeenBy(int viewerId, bool approvedFollower) const;

    virtual unsigned char getTypeTag() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual std::string getBadge() const = 0;

    virtual bool canPostNotice() const;
    virtual bool canDeleteAnyPost() const;
    virtual bool canViewReports() const;

    virtual std::string getIdentifier() const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
std::ostream& operator<<(std::ostream& out, const Account& account);