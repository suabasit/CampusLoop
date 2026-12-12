#pragma once
#include "ui/widgets/Widget.h"

class Slider : public Widget
{
private:
    float minimum;
    float maximum;
    float value;
    bool dragging;
    bool changedNow;

public:
    Slider();

    void setRange(float low, float high);
    void setValue(float newValue);
    float getValue() const;
    bool wasChanged() const;

    void update() override;
    void draw() const override;
};