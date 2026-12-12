#include "models/FirstPostBadge.h"

std::string FirstPostBadge::name() const
{
    return "First post";
}

std::string FirstPostBadge::description() const
{
    return "Share your first post";
}

bool FirstPostBadge::isEarned(const BadgeStats& stats) const
{
    return stats.postCount >= 1;
}