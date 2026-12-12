#include "ui/widgets/Widget.h"
#include "ui/Viewport.h"

std::string Widget::pendingTooltip = "";
MouseCursor Widget::pendingCursor = MOUSE_CURSOR_DEFAULT;

Widget::Widget()
    : bounds(Rectangle{ 0, 0, 0, 0 }), visible(true), enabled(true), hovered(false), pressed(false), clicked(false), tooltip("")
{
}

Widget::Widget(Rectangle area)
    : bounds(area), visible(true), enabled(true), hovered(false), pressed(false), clicked(false), tooltip("")
{
}

Widget::~Widget()
{
}

MouseCursor Widget::cursorKind() const
{
    return MOUSE_CURSOR_POINTING_HAND;
}

void Widget::setBounds(Rectangle area)
{
    bounds = area;
}

Rectangle Widget::getBounds() const
{
    return bounds;
}

void Widget::setVisible(bool value)
{
    visible = value;
}

bool Widget::isVisible() const
{
    return visible;
}

void Widget::setEnabled(bool value)
{
    enabled = value;
}

bool Widget::isEnabled() const
{
    return enabled;
}

void Widget::setTooltip(const std::string& text)
{
    tooltip = text;
}

bool Widget::isHovered() const
{
    return hovered;
}

bool Widget::isPressed() const
{
    return pressed;
}

bool Widget::wasClicked() const
{
    return clicked;
}

bool Widget::hitTest(Vector2 point) const
{
    return CheckCollisionPointRec(point, bounds);
}

void Widget::update()
{
    clicked = false;
    if (!visible || !enabled)
    {
        hovered = false;
        pressed = false;
        return;
    }

    Vector2 point = Viewport::mouse();
    hovered = Viewport::clipAllows(point) && hitTest(point);

    if (hovered)
    {
        pendingCursor = cursorKind();
        if (!tooltip.empty())
        {
            pendingTooltip = tooltip;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            pressed = true;
        }
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        if (pressed && hovered)
        {
            clicked = true;
        }
        pressed = false;
    }
}

void Widget::beginFrame()
{
    pendingTooltip = "";
    pendingCursor = MOUSE_CURSOR_DEFAULT;
}

void Widget::applyCursor()
{
    SetMouseCursor(pendingCursor);
}

const std::string& Widget::currentTooltip()
{
    return pendingTooltip;
}

void Widget::requestCursor(MouseCursor cursor)
{
    pendingCursor = cursor;
}