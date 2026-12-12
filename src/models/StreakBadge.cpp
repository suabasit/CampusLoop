#include "models/StreakBadge.h"

StreakBadge::StreakBadge(int dayCount)
    : days(dayCount)
{
}

std::string StreakBadge::name() const
{
    return std::to_string(days) + " day streak";
}

std::string StreakBadge::description() const
{
    return "Post on " + std::to_string(days) + " days in a row";
}

bool StreakBadge::isEarned(const BadgeStats& stats) const
{
    return stats.longestStreak >= days;
}