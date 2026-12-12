#pragma once
#include "services/SortOrder.h"

class FollowingOnlyOrder : public SortOrder
{
public:
    bool operator()(const Post& first, const Post& second) const override;
    bool allows(const Post& post, int viewerId) const override;
    std::string name() const override;
};