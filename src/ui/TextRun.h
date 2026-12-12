#pragma once
#include <string>
#include "raylib.h"

enum RunKind
{
    RunPlain = 0,
    RunBold = 1,
    RunTag = 2,
    RunMention = 3,
    RunLink = 4,
    RunBreak = 5,
    RunEmoji = 6
};

class TextRun
{
private:
    RunKind kind;
    std::string text;
    std::string target;
    bool joined;
    float x;
    float y;
    float width;

public:
    TextRun();
    TextRun(RunKind runKind, const std::string& value, const std::string& linkTarget, bool joinsPrevious);

    RunKind getKind() const;
    const std::string& getText() const;
    const std::string& getTarget() const;
    bool joinsPrevious() const;
    bool isLink() const;
    bool isBold() const;
    bool isBreak() const;
    bool isEmoji() const;
    int emojiCell() const;

    void place(float left, float top, float runWidth);
    float getX() const;
    float getY() const;
    float getWidth() const;
    Rectangle boxAt(float originX, float originY, float lineHeight) const;
};
