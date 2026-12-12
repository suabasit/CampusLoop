#include "ui/widgets/Slider.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

Slider::Slider()
    : Widget(), minimum(0.0f), maximum(1.0f), value(0.0f), dragging(false), changedNow(false)
{
}

void Slider::setRange(float low, float high)
{
    minimum = low;
    maximum = high;
    setValue(value);
}

void Slider::setValue(float newValue)
{
    if (newValue < minimum)
    {
        newValue = minimum;
    }
    if (newValue > maximum)
    {
        newValue = maximum;
    }
    value = newValue;
}

float Slider::getValue() const
{
    return value;
}

bool Slider::wasChanged() const
{
    return changedNow;
}

void Slider::update()
{
    Widget::update();
    changedNow = false;

    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        dragging = true;
    }
    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        dragging = false;
    }
    if (dragging)
    {
        float ratio = (Viewport::mouse().x - bounds.x) / bounds.width;
        float before = value;
        setValue(minimum + ratio * (maximum - minimum));
        if (value != before)
        {
            changedNow = true;
        }
    }
}

void Slider::draw() const
{
    if (!visible)
    {
        return;
    }
    Theme& theme = Theme::get();
    float middle = bounds.y + bounds.height / 2.0f;
    Rectangle track = Rectangle{ bounds.x, middle - 3.0f, bounds.width, 6.0f };
    Painter::roundRect(track, 3.0f, theme.border);

    float ratio = 0.0f;
    if (maximum > minimum)
    {
        ratio = (value - minimum) / (maximum - minimum);
    }
    Rectangle filled = Rectangle{ bounds.x, middle - 3.0f, bounds.width * ratio, 6.0f };
    Painter::roundRect(filled, 3.0f, theme.accent);
    DrawCircleV(Vector2{ bounds.x + bounds.width * ratio, middle }, 10.0f, theme.accent);
}