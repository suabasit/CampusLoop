#pragma once
#include "services/Filter.h"

class BlurFilter : public Filter
{
public:
    BlurFilter();

    void operator()(Picture& picture) const override;
    std::string name() const override;
    float maxStrength() const override;
};