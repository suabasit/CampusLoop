#include "services/BlurFilter.h"

BlurFilter::BlurFilter()
    : Filter(0.0f)
{
}

std::string BlurFilter::name() const
{
    return "Blur";
}

float BlurFilter::maxStrength() const
{
    return 10.0f;
}

void BlurFilter::operator()(Picture& picture) const
{
    if (!picture.isLoaded())
    {
        return;
    }
    int size = static_cast<int>(getStrength() * picture.width() / 400.0f);
    if (size < 1)
    {
        return;
    }
    picture.makeRgba();
    ImageBlurGaussian(&picture.raw(), size);
}