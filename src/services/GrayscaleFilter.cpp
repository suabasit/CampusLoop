#include "services/GrayscaleFilter.h"

GrayscaleFilter::GrayscaleFilter()
    : Filter(0.0f)
{
}

std::string GrayscaleFilter::name() const
{
    return "Grayscale";
}

void GrayscaleFilter::operator()(Picture& picture) const
{
    if (!picture.isLoaded())
    {
        return;
    }
    picture.makeRgba();
    unsigned char* data = picture.pixels();
    int total = picture.width() * picture.height();
    float amount = getStrength() / 100.0f;
    for (int i = 0; i < total; i++)
    {
        unsigned char* p = data + i * 4;
        float light = 0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2];
        p[0] = static_cast<unsigned char>(p[0] + (light - p[0]) * amount);
        p[1] = static_cast<unsigned char>(p[1] + (light - p[1]) * amount);
        p[2] = static_cast<unsigned char>(p[2] + (light - p[2]) * amount);
    }
}