#pragma once
#include <string>
#include "raylib.h"
#include "core/List.h"
#include "ui/TextRun.h"

class TextLayout
{
private:
    List<TextRun> runs;
    float size;
    float gap;
    float maxWidth;
    int lines;

    static bool isWebAddress(const std::string& word);
    static bool isTrailingMark(char c);
    static void splitWord(const std::string& word, bool bold, List<TextRun>& pieces);
    static void classifyText(const std::string& word, bool bold, List<TextRun>& pieces, bool& first);
    static bool matchEmoji(const std::string& word, size_t at, int& cell, size_t& used);
    float pieceWidth(const TextRun& piece) const;
    static void splitText(const std::string& text, List<TextRun>& pieces);

    float wordWidth(const List<TextRun>& pieces, int first) const;
    void addPlaced(const TextRun& piece, float& cursor);
    void breakLong(const TextRun& piece, float& cursor);
    void newLine(float& cursor);

public:
    TextLayout();

    void build(const std::string& text, float width, float textSize, float lineGap);

    int runCount() const;
    const TextRun& runAt(int index) const;
    int lineCount() const;
    float height() const;
    float widest() const;

    void draw(float x, float y, Color color, Color linkColor) const;
    bool hitTest(float x, float y, Vector2 point, TextRun& found) const;
};
