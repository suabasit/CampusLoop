#include "services/ContrastFilter.h"

ContrastFilter::ContrastFilter()
    : Filter(0.0f)
{
}

std::string ContrastFilter::name() const
{
    return "Contrast";
}

float ContrastFilter::minStrength() const
{
    return -100.0f;
}

void ContrastFilter::operator()(Picture& picture) const
{
    if (!picture.isLoaded())
    {
        return;
    }
    picture.makeRgba();
    ImageColorContrast(&picture.raw(), static_cast<int>(getStrength()));
}