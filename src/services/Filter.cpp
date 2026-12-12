#include "services/Filter.h"

Filter::Filter(float initial)
    : strength(initial)
{
}

Filter::~Filter()
{
}

float Filter::minStrength() const
{
    return 0.0f;
}

float Filter::maxStrength() const
{
    return 100.0f;
}

Filter& Filter::withStrength(float value)
{
    if (value < minStrength())
    {
        value = minStrength();
    }
    if (value > maxStrength())
    {
        value = maxStrength();
    }
    strength = value;
    return *this;
}

float Filter::getStrength() const
{
    return strength;
}

bool Filter::changesPicture() const
{
    return strength != 0.0f;
}

void Filter::applyTo(Picture& picture) const
{
    if (changesPicture())
    {
        (*this)(picture);
    }
}