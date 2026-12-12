#pragma once
#include "ui/widgets/Widget.h"

class Toggle : public Widget
{
private:
    bool on;
    bool changedNow;

public:
    Toggle();

    bool isOn() const;
    void setOn(bool value);
    bool wasChanged() const;

    void update() override;
    void draw() const override;
};