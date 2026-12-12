#pragma once
#include <string>
#include "raylib.h"
#include "core/List.h"

// One face of the interface font, drawn at one size.
struct FontFace
{
    int pixels = 0;
    bool bold = false;
    Font font = Font{};
};

class Painter
{
private:
    static List<FontFace> faces;
    static std::string regularData;
    static std::string boldData;

    static bool drawsBold(float size, bool bold);
    static const Font& face(float size, bool bold);
    static float emSize(const Font& font);
    static void addWord(List<std::string>& lines, std::string& line, const std::string& word, float maxWidth, float size);

public:
    static void init();
    static void shutdown();

    static void text(const std::string& value, float x, float y, float size, Color color, bool bold = false);
    static void textCentered(const std::string& value, Rectangle box, float size, Color color, bool bold = false);
    static float width(const std::string& value, float size, bool bold = false);
    static std::string fitted(const std::string& value, float size, float maxWidth, bool bold = false);
    static size_t characterLength(const std::string& value, size_t at);
    static void wrap(const std::string& value, float maxWidth, float size, List<std::string>& lines);
    static float drawWrapped(const std::string& value, float x, float y, float maxWidth, float size, Color color, float lineGap);

    static void roundRect(Rectangle box, float radius, Color color);
    static void roundOutline(Rectangle box, float radius, Color border, Color fill, float thickness);
    static void fillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color);

    static void icon(const std::string& name, Rectangle box, Color color, bool filled = false);
    static void appMark(Vector2 center, float size, Color color);
    static void initialCircle(Vector2 center, float radius, const std::string& name, Color color);
    static void badge(Vector2 center, int count, Color fill);
};
