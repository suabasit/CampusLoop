#include "core/Theme.h"

Theme Theme::instance;

Theme::Theme()
    : dark(false)
{
    applyColors();
}

Theme& Theme::get()
{
    return instance;
}

bool Theme::isDark() const
{
    return dark;
}

void Theme::setDark(bool value)
{
    dark = value;
    applyColors();
}

void Theme::toggle()
{
    setDark(!dark);
}

void Theme::applyColors()
{
    accent = Color{ 59, 130, 246, 255 };
    danger = Color{ 220, 53, 69, 255 };
    like = Color{ 237, 73, 86, 255 };

    if (dark)
    {
        background = Color{ 18, 18, 18, 255 };
        surface = Color{ 32, 32, 34, 255 };
        text = Color{ 242, 242, 242, 255 };
        subtext = Color{ 172, 173, 180, 255 };
        border = Color{ 58, 58, 62, 255 };
    }
    else
    {
        background = Color{ 250, 250, 250, 255 };
        surface = Color{ 255, 255, 255, 255 };
        text = Color{ 25, 25, 25, 255 };
        subtext = Color{ 92, 94, 102, 255 };
        border = Color{ 222, 222, 226, 255 };
    }
}