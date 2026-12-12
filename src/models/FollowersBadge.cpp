#include "models/FollowersBadge.h"

FollowersBadge::FollowersBadge(int count)
    : needed(count)
{
}

std::string FollowersBadge::name() const
{
    return std::to_string(needed) + " followers";
}

std::string FollowersBadge::description() const
{
    return "Be followed by " + std::to_string(needed) + " people";
}

bool FollowersBadge::isEarned(const BadgeStats& stats) const
{
    return stats.followers >= needed;
}