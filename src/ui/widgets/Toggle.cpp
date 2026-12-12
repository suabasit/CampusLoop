#include "ui/widgets/Toggle.h"
#include "ui/Painter.h"
#include "core/Theme.h"

Toggle::Toggle()
    : Widget(), on(false), changedNow(false)
{
}

bool Toggle::isOn() const
{
    return on;
}

void Toggle::setOn(bool value)
{
    on = value;
}

bool Toggle::wasChanged() const
{
    return changedNow;
}

void Toggle::update()
{
    Widget::update();
    changedNow = false;
    if (clicked)
    {
        on = !on;
        changedNow = true;
    }
}

void Toggle::draw() const
{
    if (!visible)
    {
        return;
    }
    Theme& theme = Theme::get();
    Color track = theme.border;
    if (on)
    {
        track = theme.accent;
    }
    Painter::roundRect(bounds, bounds.height / 2.0f, track);

    float knob = bounds.height - 6.0f;
    float x = bounds.x + 3.0f;
    if (on)
    {
        x = bounds.x + bounds.width - knob - 3.0f;
    }
    DrawCircleV(Vector2{ x + knob / 2.0f, bounds.y + bounds.height / 2.0f }, knob / 2.0f, WHITE);
}