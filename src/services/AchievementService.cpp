#include "services/AchievementService.h"
#include "models/FirstPostBadge.h"
#include "models/PostCountBadge.h"
#include "models/StreakBadge.h"
#include "models/FollowersBadge.h"
#include "core/Time.h"

AchievementService::AchievementService(const PostManager& postManager, const UserManager& userManager)
    : posts(postManager), users(userManager)
{
    badges.add(new FirstPostBadge());
    badges.add(new PostCountBadge(10));
    badges.add(new StreakBadge(3));
    badges.add(new StreakBadge(7));
    badges.add(new FollowersBadge(3));
}

AchievementService::~AchievementService()
{
    for (int i = 0; i < badges.count(); i++)
    {
        delete badges[i];
    }
}

void AchievementService::collectDays(int userId, List<long long>& days) const
{
    List<Post*> mine;
    posts.collectByAuthor(userId, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        long long day = mine[i]->getCreatedAt().dayNumber();
        if (!days.contains(day))
        {
            days.add(day);
        }
    }
}

int AchievementService::currentRun(const List<long long>& days)
{
    long long today = Time::now().dayNumber();
    long long day = today;
    if (!days.contains(day))
    {
        day = today - 1;
    }
    int total = 0;
    while (days.contains(day))
    {
        total++;
        day--;
    }
    return total;
}

int AchievementService::longestRun(const List<long long>& days)
{
    int best = 0;
    for (int i = 0; i < days.count(); i++)
    {
        if (days.contains(days[i] - 1))
        {
            continue;
        }
        int run = 1;
        long long next = days[i] + 1;
        while (days.contains(next))
        {
            run++;
            next++;
        }
        if (run > best)
        {
            best = run;
        }
    }
    return best;
}

BadgeStats AchievementService::statsFor(int userId) const
{
    List<long long> days;
    collectDays(userId, days);
    List<Post*> mine;
    posts.collectByAuthor(userId, mine);

    BadgeStats stats;
    stats.postCount = mine.count();
    stats.streak = currentRun(days);
    stats.longestStreak = longestRun(days);
    stats.followers = users.followerCount(userId);
    return stats;
}

int AchievementService::streakFor(int userId) const
{
    List<long long> days;
    collectDays(userId, days);
    return currentRun(days);
}

int AchievementService::badgeCount() const
{
    return badges.count();
}

const Badge& AchievementService::badgeAt(int index) const
{
    return *badges[index];
}

void AchievementService::collectEarned(int userId, List<const Badge*>& result) const
{
    BadgeStats stats = statsFor(userId);
    for (int i = 0; i < badges.count(); i++)
    {
        if (badges[i]->isEarned(stats))
        {
            result.add(badges[i]);
        }
    }
}