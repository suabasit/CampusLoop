#include "ui/widgets/Toast.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "raylib.h"

Toast::Toast()
    : text(""), until(0.0), showing(false)
{
}

void Toast::show(const std::string& message, double seconds)
{
    text = message;
    until = GetTime() + seconds;
    showing = true;
}

bool Toast::isVisible() const
{
    return showing;
}

void Toast::update()
{
    if (showing && GetTime() > until)
    {
        showing = false;
    }
}

void Toast::draw() const
{
    if (!showing)
    {
        return;
    }
    float size = 16.0f;
    float room = static_cast<float>(Viewport::width()) - 40.0f;
    std::string shown = Painter::fitted(text, size, room - 32.0f);
    float boxWidth = Painter::width(shown, size) + 32.0f;
    float boxHeight = 40.0f;
    Rectangle box = Rectangle{ (Viewport::width() - boxWidth) / 2.0f, static_cast<float>(Viewport::height()) - 130.0f, boxWidth, boxHeight };

    float alpha = 1.0f;
    double left = until - GetTime();
    if (left < 0.3)
    {
        alpha = static_cast<float>(left / 0.3);
    }
    Painter::roundRect(box, 20.0f, Fade(Color{ 30, 30, 32, 255 }, 0.92f * alpha));
    Painter::textCentered(shown, box, size, Fade(WHITE, alpha));
}