#pragma once
#include "services/Filter.h"

class BrightnessFilter : public Filter
{
public:
    BrightnessFilter();

    void operator()(Picture& picture) const override;
    std::string name() const override;
    float minStrength() const override;
};