#include "ui/Painter.h"
#include "ui/Viewport.h"
#include <cmath>
#include <cctype>

List<FontFace> Painter::faces;
std::string Painter::regularData = "";
std::string Painter::boldData = "";

namespace
{
    const float pi = 3.14159265f;
    const float headingSize = 20.0f;
    const float glyphScale = 1.14f;
    const int oversample = 2;

    void readFont(const char* path, std::string& data)
    {
        int length = 0;
        unsigned char* bytes = LoadFileData(path, &length);
        if (bytes != nullptr)
        {
            data.assign(reinterpret_cast<const char*>(bytes), static_cast<size_t>(length));
            UnloadFileData(bytes);
        }
    }

    Vector2 at(float cx, float cy, float u, float x, float y)
    {
        return Vector2{ cx + x * u, cy + y * u };
    }

    void line(float cx, float cy, float u, float t, Color c, float x1, float y1, float x2, float y2)
    {
        DrawLineEx(at(cx, cy, u, x1, y1), at(cx, cy, u, x2, y2), t, c);
    }

    void poly(float cx, float cy, float u, float t, Color c, const float* p, int pairs, bool closed)
    {
        for (int i = 0; i + 1 < pairs; i++)
        {
            line(cx, cy, u, t, c, p[i * 2], p[i * 2 + 1], p[i * 2 + 2], p[i * 2 + 3]);
        }
        if (closed && pairs > 2)
        {
            line(cx, cy, u, t, c, p[(pairs - 1) * 2], p[(pairs - 1) * 2 + 1], p[0], p[1]);
        }
    }

    void arc(float cx, float cy, float u, float t, Color c, float x, float y, float radius, float startDeg, float endDeg)
    {
        int steps = 24;
        for (int i = 0; i < steps; i++)
        {
            float a1 = (startDeg + (endDeg - startDeg) * i / steps) * pi / 180.0f;
            float a2 = (startDeg + (endDeg - startDeg) * (i + 1) / steps) * pi / 180.0f;
            line(cx, cy, u, t, c, x + radius * std::cos(a1), y + radius * std::sin(a1), x + radius * std::cos(a2), y + radius * std::sin(a2));
        }
    }

    void dot(float cx, float cy, float u, Color c, float x, float y, float radius)
    {
        DrawCircleV(at(cx, cy, u, x, y), radius * u, c);
    }
}

bool Painter::drawsBold(float size, bool bold)
{
    return bold || size >= headingSize;
}

void Painter::init()
{
    readFont("resources/fonts/Inter-Medium.ttf", regularData);
    readFont("resources/fonts/Inter-SemiBold.ttf", boldData);
}

void Painter::shutdown()
{
    for (int i = 0; i < faces.count(); i++)
    {
        UnloadFont(faces[i].font);
    }
    faces.clear();
}

// Each size gets its own glyph atlas, made at twice the size it is shown at.
// Halving it on screen keeps small text sharp and the letter spacing even.
const Font& Painter::face(float size, bool bold)
{
    static const Font fallback = GetFontDefault();
    const std::string& data = drawsBold(size, bold) ? boldData : regularData;
    if (data.empty())
    {
        return fallback;
    }
    bool heavy = drawsBold(size, bold);
    int pixels = static_cast<int>(size * glyphScale * Viewport::scale() + 0.5f) * oversample;
    for (int i = 0; i < faces.count(); i++)
    {
        if (faces[i].pixels == pixels && faces[i].bold == heavy)
        {
            return faces[i].font;
        }
    }

    List<int> codes;
    for (int code = 32; code <= 126; code++)
    {
        codes.add(code);
    }
    for (int code = 160; code <= 255; code++)
    {
        codes.add(code);
    }
    const int extras[] = { 0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2026 };
    for (int code : extras)
    {
        codes.add(code);
    }

    FontFace made;
    made.pixels = pixels;
    made.bold = heavy;
    SetTraceLogLevel(LOG_ERROR); // raylib warns about every tall glyph
    made.font = LoadFontFromMemory(".ttf", reinterpret_cast<const unsigned char*>(data.data()), static_cast<int>(data.length()), pixels, &codes[0], codes.count());
    SetTraceLogLevel(LOG_WARNING);
    if (made.font.texture.id == 0)
    {
        return fallback;
    }
    SetTextureFilter(made.font.texture, TEXTURE_FILTER_BILINEAR);
    faces.add(made);
    return faces[faces.count() - 1].font;
}

float Painter::emSize(const Font& font)
{
    return font.baseSize / (oversample * Viewport::scale());
}

void Painter::text(const std::string& value, float x, float y, float size, Color color, bool bold)
{
    const Font& font = face(size, bold);
    float em = emSize(font);
    float ratio = Viewport::scale();
    // Callers place text by its nominal size, so centre the taller glyph box on
    // that line and start on a whole screen pixel.
    float left = std::round(x * ratio) / ratio;
    float top = std::round((y - (em - size) / 2.0f) * ratio) / ratio;
    DrawTextEx(font, value.c_str(), Vector2{ left, top }, em, 0.0f, color);
}

void Painter::textCentered(const std::string& value, Rectangle box, float size, Color color, bool bold)
{
    float w = width(value, size, bold);
    float x = box.x + (box.width - w) / 2.0f;
    float y = box.y + (box.height - size) / 2.0f;
    text(value, x, y, size, color, bold);
}

float Painter::width(const std::string& value, float size, bool bold)
{
    const Font& font = face(size, bold);
    return MeasureTextEx(font, value.c_str(), emSize(font), 0.0f).x;
}

// Bytes in the UTF-8 character that starts at this position.
size_t Painter::characterLength(const std::string& value, size_t at)
{
    size_t length = 1;
    while (at + length < value.length() && (static_cast<unsigned char>(value[at + length]) & 0xC0) == 0x80)
    {
        length++;
    }
    return length;
}

std::string Painter::fitted(const std::string& value, float size, float maxWidth, bool bold)
{
    std::string line = value;
    for (size_t i = 0; i < line.length(); i++)
    {
        if (line[i] == '\n')
        {
            line[i] = ' ';
        }
    }
    if (width(line, size, bold) <= maxWidth)
    {
        return line;
    }
    while (!line.empty() && width(line + "...", size, bold) > maxWidth)
    {
        while (line.length() > 1 && (static_cast<unsigned char>(line.back()) & 0xC0) == 0x80)
        {
            line.pop_back();
        }
        line.pop_back();
    }
    while (!line.empty() && line.back() == ' ')
    {
        line.pop_back();
    }
    return line + "...";
}

void Painter::addWord(List<std::string>& lines, std::string& line, const std::string& word, float maxWidth, float size)
{
    if (word.empty())
    {
        return;
    }
    std::string candidate = word;
    if (!line.empty())
    {
        candidate = line + " " + word;
    }
    if (width(candidate, size) <= maxWidth)
    {
        line = candidate;
        return;
    }
    if (!line.empty())
    {
        lines.add(line);
        line = "";
    }
    std::string piece = "";
    size_t i = 0;
    while (i < word.length())
    {
        std::string letter = word.substr(i, characterLength(word, i));
        if (!piece.empty() && width(piece + letter, size) > maxWidth)
        {
            lines.add(piece);
            piece = "";
        }
        piece += letter;
        i += letter.length();
    }
    line = piece;
}

void Painter::wrap(const std::string& value, float maxWidth, float size, List<std::string>& lines)
{
    std::string line = "";
    std::string word = "";
    for (size_t i = 0; i < value.length(); i++)
    {
        char c = value[i];
        if (c == ' ' || c == '\n')
        {
            addWord(lines, line, word, maxWidth, size);
            word = "";
            if (c == '\n')
            {
                lines.add(line);
                line = "";
            }
        }
        else
        {
            word += c;
        }
    }
    addWord(lines, line, word, maxWidth, size);
    if (!line.empty())
    {
        lines.add(line);
    }
}

float Painter::drawWrapped(const std::string& value, float x, float y, float maxWidth, float size, Color color, float lineGap)
{
    List<std::string> lines;
    wrap(value, maxWidth, size, lines);
    float top = y;
    for (int i = 0; i < lines.count(); i++)
    {
        text(lines[i], x, top, size, color);
        top = top + size + lineGap;
    }
    return top - y;
}

void Painter::roundRect(Rectangle box, float radius, Color color)
{
    float smaller = box.width;
    if (box.height < smaller)
    {
        smaller = box.height;
    }
    float roundness = 0.0f;
    if (smaller > 0.0f)
    {
        roundness = radius * 2.0f / smaller;
    }
    if (roundness > 1.0f)
    {
        roundness = 1.0f;
    }
    DrawRectangleRounded(box, roundness, 10, color);
}

void Painter::roundOutline(Rectangle box, float radius, Color border, Color fill, float thickness)
{
    roundRect(box, radius, border);
    Rectangle inner = Rectangle{ box.x + thickness, box.y + thickness, box.width - thickness * 2.0f, box.height - thickness * 2.0f };
    float innerRadius = radius - thickness;
    if (innerRadius < 0.0f)
    {
        innerRadius = 0.0f;
    }
    roundRect(inner, innerRadius, fill);
}

void Painter::fillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color)
{
    DrawTriangle(a, b, c, color);
    DrawTriangle(a, c, b, color);
}

void Painter::icon(const std::string& name, Rectangle box, Color color, bool filled)
{
    float side = box.width;
    if (box.height < side)
    {
        side = box.height;
    }
    float cx = box.x + box.width / 2.0f;
    float cy = box.y + box.height / 2.0f;
    float u = side / 24.0f;
    float t = 2.0f * u;
    if (t < 1.5f)
    {
        t = 1.5f;
    }

    if (name == "home")
    {
        const float roof[] = { -10, 0, 0, -9, 10, 0 };
        poly(cx, cy, u, t, color, roof, 3, false);
        const float walls[] = { -7, -1, -7, 9, 7, 9, 7, -1 };
        poly(cx, cy, u, t, color, walls, 4, false);
        const float door[] = { -2, 9, -2, 3, 2, 3, 2, 9 };
        poly(cx, cy, u, t, color, door, 4, false);
    }
    else if (name == "search")
    {
        arc(cx, cy, u, t, color, -2, -2, 7, 0, 360);
        line(cx, cy, u, t, color, 3, 3, 10, 10);
    }
    else if (name == "plus")
    {
        const float frame[] = { -10, -10, 10, -10, 10, 10, -10, 10 };
        poly(cx, cy, u, t, color, frame, 4, true);
        line(cx, cy, u, t, color, -5, 0, 5, 0);
        line(cx, cy, u, t, color, 0, -5, 0, 5);
    }
    else if (name == "bell")
    {
        const float shape[] = { -7, 6, -6, -2, -3, -7, 3, -7, 6, -2, 7, 6 };
        poly(cx, cy, u, t, color, shape, 6, true);
        dot(cx, cy, u, color, 0, 9, 2);
    }
    else if (name == "user")
    {
        arc(cx, cy, u, t, color, 0, -4, 5, 0, 360);
        arc(cx, cy, u, t, color, 0, 12, 9, 180, 360);
    }
    else if (name == "users")
    {
        arc(cx, cy, u, t, color, -4, -4, 4, 0, 360);
        arc(cx, cy, u, t, color, 5, -3, 3, 0, 360);
        arc(cx, cy, u, t, color, -4, 10, 7, 180, 360);
        arc(cx, cy, u, t, color, 6, 9, 5, 200, 340);
    }
    else if (name == "heart")
    {
        float points[64];
        int count = 32;
        for (int i = 0; i < count; i++)
        {
            float a = 2.0f * pi * i / count;
            float hx = 16.0f * std::sin(a) * std::sin(a) * std::sin(a);
            float hy = 13.0f * std::cos(a) - 5.0f * std::cos(2.0f * a) - 2.0f * std::cos(3.0f * a) - std::cos(4.0f * a);
            points[i * 2] = hx * 0.72f;
            points[i * 2 + 1] = -(hy - 2.5f) * 0.72f;
        }
        if (filled)
        {
            Vector2 middle = at(cx, cy, u, 0, -1);
            for (int i = 0; i < count; i++)
            {
                int next = (i + 1) % count;
                fillTriangle(middle, at(cx, cy, u, points[i * 2], points[i * 2 + 1]), at(cx, cy, u, points[next * 2], points[next * 2 + 1]), color);
            }
        }
        else
        {
            poly(cx, cy, u, t, color, points, count, true);
        }
    }
    else if (name == "comment")
    {
        const float bubble[] = { -10, -9, 10, -9, 10, 5, 2, 5, -5, 10, -4, 5, -10, 5 };
        poly(cx, cy, u, t, color, bubble, 7, true);
    }
    else if (name == "send")
    {
        const float plane[] = { -10, -2, 10, -9, 3, 10 };
        poly(cx, cy, u, t, color, plane, 3, true);
        line(cx, cy, u, t, color, 10, -9, -2, 2);
    }
    else if (name == "bookmark")
    {
        const float flag[] = { -6, -10, 6, -10, 6, 10, 0, 5, -6, 10 };
        poly(cx, cy, u, t, color, flag, 5, true);
    }
    else if (name == "back")
    {
        const float chevron[] = { 5, -9, -4, 0, 5, 9 };
        poly(cx, cy, u, t, color, chevron, 3, false);
    }
    else if (name == "forward")
    {
        const float chevron[] = { -5, -9, 4, 0, -5, 9 };
        poly(cx, cy, u, t, color, chevron, 3, false);
    }
    else if (name == "close")
    {
        line(cx, cy, u, t, color, -8, -8, 8, 8);
        line(cx, cy, u, t, color, 8, -8, -8, 8);
    }
    else if (name == "gear")
    {
        arc(cx, cy, u, t, color, 0, 0, 6, 0, 360);
        arc(cx, cy, u, t, color, 0, 0, 2, 0, 360);
        for (int k = 0; k < 8; k++)
        {
            float a = k * 45.0f * pi / 180.0f;
            line(cx, cy, u, t, color, 6.0f * std::cos(a), 6.0f * std::sin(a), 10.0f * std::cos(a), 10.0f * std::sin(a));
        }
    }
    else if (name == "dots")
    {
        dot(cx, cy, u, color, -7, 0, 2);
        dot(cx, cy, u, color, 0, 0, 2);
        dot(cx, cy, u, color, 7, 0, 2);
    }
    else if (name == "check")
    {
        const float tick[] = { -8, 0, -3, 6, 8, -6 };
        poly(cx, cy, u, t, color, tick, 3, false);
    }
    else if (name == "pin")
    {
        dot(cx, cy, u, color, 0, -4, 5);
        line(cx, cy, u, t, color, 0, 1, 0, 10);
    }
    else if (name == "calendar")
    {
        const float frame[] = { -9, -7, 9, -7, 9, 9, -9, 9 };
        poly(cx, cy, u, t, color, frame, 4, true);
        line(cx, cy, u, t, color, -9, -2, 9, -2);
        line(cx, cy, u, t, color, -4, -10, -4, -5);
        line(cx, cy, u, t, color, 4, -10, 4, -5);
    }
    else if (name == "story")
    {
        arc(cx, cy, u, t, color, 0, 0, 10, 20, 340);
        dot(cx, cy, u, color, 0, 0, 4);
        dot(cx, cy, u, color, 9, -4, 1.5f);
    }
    else if (name == "megaphone")
    {
        const float horn[] = { -9, -3, -3, -3, 7, -9, 7, 9, -3, 3, -9, 3 };
        poly(cx, cy, u, t, color, horn, 6, true);
        line(cx, cy, u, t, color, -6, 3, -5, 9);
    }
    else
    {
        const float box4[] = { -8, -8, 8, -8, 8, 8, -8, 8 };
        poly(cx, cy, u, t, color, box4, 4, true);
    }
}

// An open loop with a person-like dot joining it.
void Painter::appMark(Vector2 center, float size, Color color)
{
    float radius = size * 0.42f;
    float stroke = size * 0.13f;
    float middle = radius - stroke / 2.0f;
    DrawRing(center, radius - stroke, radius, -8.0f, 278.0f, 64, color);
    float ends[2] = { -8.0f, 278.0f };
    for (float end : ends)
    {
        float angle = end * pi / 180.0f;
        DrawCircleV(Vector2{ center.x + middle * std::cos(angle), center.y + middle * std::sin(angle) }, stroke / 2.0f, color);
    }
    float angle = -45.0f * pi / 180.0f;
    DrawCircleV(Vector2{ center.x + middle * 1.08f * std::cos(angle), center.y + middle * 1.08f * std::sin(angle) }, size * 0.105f, color);
}

void Painter::initialCircle(Vector2 center, float radius, const std::string& name, Color color)
{
    DrawCircleV(center, radius, color);
    std::string letter = "?";
    if (!name.empty())
    {
        letter = std::string(1, static_cast<char>(std::toupper(static_cast<unsigned char>(name[0]))));
    }
    Rectangle box = Rectangle{ center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f };
    textCentered(letter, box, radius * 1.0f, WHITE, true);
}


void Painter::badge(Vector2 center, int count, Color fill)
{
    if (count <= 0)
    {
        return;
    }
    std::string label = std::to_string(count);
    if (count > 99)
    {
        label = "99+";
    }
    float size = 11.0f;
    float boxWidth = width(label, size) + 10.0f;
    if (boxWidth < 18.0f)
    {
        boxWidth = 18.0f;
    }
    Rectangle box = Rectangle{ center.x - boxWidth / 2.0f, center.y - 9.0f, boxWidth, 18.0f };
    roundRect(box, 9.0f, fill);
    textCentered(label, box, size, WHITE, true);
}
