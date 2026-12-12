#pragma once
#include "services/Filter.h"

class GrayscaleFilter : public Filter
{
public:
    GrayscaleFilter();

    void operator()(Picture& picture) const override;
    std::string name() const override;
};