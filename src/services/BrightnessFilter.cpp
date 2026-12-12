#include "services/BrightnessFilter.h"

BrightnessFilter::BrightnessFilter()
    : Filter(0.0f)
{
}

std::string BrightnessFilter::name() const
{
    return "Brightness";
}

float BrightnessFilter::minStrength() const
{
    return -100.0f;
}

void BrightnessFilter::operator()(Picture& picture) const
{
    if (!picture.isLoaded())
    {
        return;
    }
    picture.makeRgba();
    ImageColorBrightness(&picture.raw(), static_cast<int>(getStrength() * 2.55f));
}