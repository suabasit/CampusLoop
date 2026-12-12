#include "models/PostCountBadge.h"

PostCountBadge::PostCountBadge(int count)
    : needed(count)
{
}

std::string PostCountBadge::name() const
{
    return std::to_string(needed) + " posts";
}

std::string PostCountBadge::description() const
{
    return "Share " + std::to_string(needed) + " posts";
}

bool PostCountBadge::isEarned(const BadgeStats& stats) const
{
    return stats.postCount >= needed;
}