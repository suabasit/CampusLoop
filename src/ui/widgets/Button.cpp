#include "ui/widgets/Button.h"
#include "ui/Painter.h"
#include "core/Theme.h"

Button::Button()
    : Widget(), label(""), iconName(""), style(ButtonFilled), tint(WHITE), useTint(false)
{
}

Button::Button(const std::string& text, ButtonStyle buttonStyle)
    : Widget(), label(text), iconName(""), style(buttonStyle), tint(WHITE), useTint(false)
{
}

void Button::setLabel(const std::string& text)
{
    label = text;
}

void Button::setIcon(const std::string& name)
{
    iconName = name;
}

void Button::setStyle(ButtonStyle buttonStyle)
{
    style = buttonStyle;
}

void Button::setTint(Color color)
{
    tint = color;
    useTint = true;
}

void Button::clearTint()
{
    useTint = false;
}

void Button::drawInside(Color ink) const
{
    if (label.empty())
    {
        if (!iconName.empty())
        {
            float side = bounds.width;
            if (bounds.height < side)
            {
                side = bounds.height;
            }
            side = side * 0.55f;
            Rectangle box = Rectangle{ bounds.x + (bounds.width - side) / 2.0f, bounds.y + (bounds.height - side) / 2.0f, side, side };
            Painter::icon(iconName, box, ink);
        }
        return;
    }

    float size = 17.0f;
    while (iconName.empty() && size > 12.0f && Painter::width(label, size, true) > bounds.width - 12.0f)
    {
        size = size - 1.0f;
    }
    float textWidth = Painter::width(label, size, true);
    if (iconName.empty())
    {
        Painter::textCentered(label, bounds, size, ink, true);
        return;
    }

    float iconSize = 20.0f;
    float total = iconSize + 8.0f + textWidth;
    float startX = bounds.x + (bounds.width - total) / 2.0f;
    Rectangle box = Rectangle{ startX, bounds.y + (bounds.height - iconSize) / 2.0f, iconSize, iconSize };
    Painter::icon(iconName, box, ink);
    Painter::text(label, startX + iconSize + 8.0f, bounds.y + (bounds.height - size) / 2.0f, size, ink, true);
}

void Button::draw() const
{
    if (!visible)
    {
        return;
    }
    Theme& theme = Theme::get();
    float radius = 10.0f;

    Color main = theme.accent;
    if (useTint)
    {
        main = tint;
    }

    if (style == ButtonPlain)
    {
        Color ink = theme.text;
        if (useTint)
        {
            ink = tint;
        }
        if (!enabled)
        {
            ink = theme.subtext;
        }
        if (hovered)
        {
            Painter::roundRect(bounds, radius, Fade(theme.border, 0.6f));
        }
        drawInside(ink);
        return;
    }

    if (style == ButtonOutline)
    {
        Color ink = main;
        Color edge = main;
        if (!enabled)
        {
            ink = theme.subtext;
            edge = theme.border;
        }
        Color fill = theme.surface;
        if (hovered && enabled)
        {
            fill = Fade(main, 0.10f);
            fill = Color{ static_cast<unsigned char>((theme.surface.r * 90 + main.r * 10) / 100), static_cast<unsigned char>((theme.surface.g * 90 + main.g * 10) / 100), static_cast<unsigned char>((theme.surface.b * 90 + main.b * 10) / 100), 255 };
        }
        Painter::roundOutline(bounds, radius, edge, fill, 1.5f);
        drawInside(ink);
        return;
    }

    Color fill = main;
    Color ink = WHITE;
    if (!enabled)
    {
        fill = theme.border;
        ink = theme.subtext;
    }
    else if (pressed)
    {
        fill = ColorBrightness(main, -0.2f);
    }
    else if (hovered)
    {
        fill = ColorBrightness(main, 0.12f);
    }
    Painter::roundRect(bounds, radius, fill);
    drawInside(ink);
}
