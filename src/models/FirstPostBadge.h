#pragma once
#include "models/Badge.h"

class FirstPostBadge : public Badge
{
public:
    std::string name() const override;
    std::string description() const override;
    bool isEarned(const BadgeStats& stats) const override;
};