#include "services/ProfileSummary.h"

ProfileSummary::ProfileSummary(const Account& account, int postTotal, int followerTotal, int followingTotal, int streakDays, const List<std::string>& badgeNames)
    : username(account.getUsername()), displayName(account.getDisplayName()), typeName(account.getTypeName()),
    identifier(account.getIdentifier()), bio(account.getBio()), joined(account.getCreatedAt()),
    posts(postTotal), followers(followerTotal), following(followingTotal), streak(streakDays), badges(badgeNames)
{
}

std::ostream& operator<<(std::ostream& out, const ProfileSummary& summary)
{
    out << "CampusLoop profile summary\n";
    out << "-------------------------\n";
    out << "Name: " << summary.displayName << "\n";
    out << "Username: @" << summary.username << "\n";
    out << "Account type: " << summary.typeName << "\n";
    if (summary.identifier != "-")
    {
        out << "Student ID: " << summary.identifier << "\n";
    }
    out << "Joined: " << summary.joined << "\n";
    if (!summary.bio.empty())
    {
        out << "Bio: " << summary.bio << "\n";
    }
    out << "Posts: " << summary.posts << "\n";
    out << "Followers: " << summary.followers << "\n";
    out << "Following: " << summary.following << "\n";
    out << "Current streak: " << summary.streak << " days\n";
    out << "Badges: ";
    if (summary.badges.isEmpty())
    {
        out << "none yet";
    }
    for (int i = 0; i < summary.badges.count(); i++)
    {
        if (i > 0)
        {
            out << ", ";
        }
        out << summary.badges[i];
    }
    out << "\n";
    return out;
}