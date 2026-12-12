#pragma once
#include <string>
#include "raylib.h"

class RichText
{
public:
    static float height(const std::string& text, float width, float size, float gap);
    static void draw(const std::string& text, float x, float y, float width, float size, float gap, Color color, Color linkColor);
    static bool tokenAt(const std::string& text, float x, float y, float width, float size, float gap, Vector2 point, std::string& token);
};