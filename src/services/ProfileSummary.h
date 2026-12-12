#pragma once
#include <iostream>
#include <string>
#include "core/List.h"
#include "core/Time.h"
#include "models/Account.h"

class ProfileSummary
{
private:
    std::string username;
    std::string displayName;
    std::string typeName;
    std::string identifier;
    std::string bio;
    Time joined;
    int posts;
    int followers;
    int following;
    int streak;
    List<std::string> badges;

public:
    ProfileSummary(const Account& account, int postTotal, int followerTotal, int followingTotal, int streakDays, const List<std::string>& badgeNames);

    friend std::ostream& operator<<(std::ostream& out, const ProfileSummary& summary);
};