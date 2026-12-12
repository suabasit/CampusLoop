#pragma once
#include "models/Badge.h"

class PostCountBadge : public Badge
{
private:
    int needed;

public:
    explicit PostCountBadge(int count);

    std::string name() const override;
    std::string description() const override;
    bool isEarned(const BadgeStats& stats) const override;
};