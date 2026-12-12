#pragma once
#include <string>
#include "services/Picture.h"

class Filter
{
private:
    float strength;

protected:
    explicit Filter(float initial);

public:
    virtual ~Filter();

    virtual void operator()(Picture& picture) const = 0;
    virtual std::string name() const = 0;
    virtual float minStrength() const;
    virtual float maxStrength() const;

    Filter& withStrength(float value);
    float getStrength() const;
    bool changesPicture() const;
    void applyTo(Picture& picture) const;
};