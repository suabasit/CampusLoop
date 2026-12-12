#pragma once
#include "raylib.h"

class Viewport
{
private:
    static int columnWidth;
    static int columnHeight;
    static int offsetX;
    static float ratio;
    static bool clipOn;
    static Rectangle clipBox;

public:
    static constexpr int maxWidth = 480;

    static void refresh();
    static int width();
    static int height();
    static int left();
    static float scale();

    static Vector2 mouse();
    static bool clipAllows(Vector2 point);
    static bool over(Rectangle area);

    static void setClip(Rectangle box);
    static void clearClip();

    static void beginScissor(Rectangle box);
    static void endScissor();
    static Camera2D camera();
};
