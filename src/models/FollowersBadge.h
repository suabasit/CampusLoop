#pragma once
#include "models/Badge.h"

class FollowersBadge : public Badge
{
private:
    int needed;

public:
    explicit FollowersBadge(int count);

    std::string name() const override;
    std::string description() const override;
    bool isEarned(const BadgeStats& stats) const override;
};