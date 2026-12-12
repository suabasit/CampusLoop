#include "ui/Viewport.h"
#include "core/Platform.h"
#include <cmath>

int Viewport::columnWidth = 480;
int Viewport::columnHeight = 820;
int Viewport::offsetX = 0;
float Viewport::ratio = 1.0f;
bool Viewport::clipOn = false;
Rectangle Viewport::clipBox = Rectangle{ 0, 0, 0, 0 };

void Viewport::refresh()
{
    ratio = Platform::pixelRatio();
    int screenWidth = static_cast<int>(GetScreenWidth() / ratio);
    columnHeight = static_cast<int>(std::ceil(GetScreenHeight() / ratio));
    columnWidth = screenWidth;
    if (columnWidth > maxWidth)
    {
        columnWidth = maxWidth;
    }
    offsetX = (screenWidth - columnWidth) / 2;
}

int Viewport::width()
{
    return columnWidth;
}

int Viewport::height()
{
    return columnHeight;
}

float Viewport::scale()
{
    return ratio;
}

int Viewport::left()
{
    return offsetX;
}

Vector2 Viewport::mouse()
{
    Vector2 point = GetMousePosition();
    point.x = point.x / ratio - static_cast<float>(offsetX);
    point.y = point.y / ratio;
    return point;
}

bool Viewport::clipAllows(Vector2 point)
{
    if (!clipOn)
    {
        return true;
    }
    return CheckCollisionPointRec(point, clipBox);
}

bool Viewport::over(Rectangle area)
{
    Vector2 point = mouse();
    if (!clipAllows(point))
    {
        return false;
    }
    return CheckCollisionPointRec(point, area);
}

void Viewport::setClip(Rectangle box)
{
    clipBox = box;
    clipOn = true;
}

void Viewport::clearClip()
{
    clipOn = false;
}

void Viewport::beginScissor(Rectangle box)
{
    int left = static_cast<int>(std::floor((box.x + offsetX) * ratio));
    int top = static_cast<int>(std::floor(box.y * ratio));
    int right = static_cast<int>(std::ceil((box.x + offsetX + box.width) * ratio));
    int bottom = static_cast<int>(std::ceil((box.y + box.height) * ratio));
    BeginScissorMode(left, top, right - left, bottom - top);
}

void Viewport::endScissor()
{
    EndScissorMode();
}

Camera2D Viewport::camera()
{
    Camera2D view = {};
    view.offset = Vector2{ static_cast<float>(offsetX) * ratio, 0.0f };
    view.target = Vector2{ 0.0f, 0.0f };
    view.rotation = 0.0f;
    view.zoom = ratio;
    return view;
}
