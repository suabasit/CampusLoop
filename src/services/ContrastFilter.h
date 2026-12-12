#pragma once
#include "services/Filter.h"

class ContrastFilter : public Filter
{
public:
    ContrastFilter();

    void operator()(Picture& picture) const override;
    std::string name() const override;
    float minStrength() const override;
};