#pragma once
#include "core/List.h"
#include "models/Badge.h"
#include "services/PostManager.h"
#include "services/UserManager.h"

class AchievementService
{
private:
    const PostManager& posts;
    const UserManager& users;
    List<Badge*> badges;

    AchievementService(const AchievementService& other) = delete;
    AchievementService& operator=(const AchievementService& other) = delete;

    void collectDays(int userId, List<long long>& days) const;
    static int currentRun(const List<long long>& days);
    static int longestRun(const List<long long>& days);

public:
    AchievementService(const PostManager& postManager, const UserManager& userManager);
    ~AchievementService();

    BadgeStats statsFor(int userId) const;
    int streakFor(int userId) const;

    int badgeCount() const;
    const Badge& badgeAt(int index) const;
    void collectEarned(int userId, List<const Badge*>& result) const;
};