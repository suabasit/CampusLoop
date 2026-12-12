#pragma once
#include "services/SortOrder.h"

class NewestOrder : public SortOrder
{
public:
    bool operator()(const Post& first, const Post& second) const override;
    std::string name() const override;
};