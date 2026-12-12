#pragma once
#include <string>

struct BadgeStats
{
    int postCount;
    int streak;
    int longestStreak;
    int followers;
};

class Badge
{
public:
    virtual ~Badge();

    virtual std::string name() const = 0;
    virtual std::string description() const = 0;
    virtual bool isEarned(const BadgeStats& stats) const = 0;
};