#pragma once
#include "models/Badge.h"

class StreakBadge : public Badge
{
private:
    int days;

public:
    explicit StreakBadge(int dayCount);

    std::string name() const override;
    std::string description() const override;
    bool isEarned(const BadgeStats& stats) const override;
};