#include "ui/TextRun.h"

TextRun::TextRun()
    : kind(RunPlain), text(""), target(""), joined(false), x(0.0f), y(0.0f), width(0.0f)
{
}

TextRun::TextRun(RunKind runKind, const std::string& value, const std::string& linkTarget, bool joinsPrevious)
    : kind(runKind), text(value), target(linkTarget), joined(joinsPrevious), x(0.0f), y(0.0f), width(0.0f)
{
}

RunKind TextRun::getKind() const
{
    return kind;
}

const std::string& TextRun::getText() const
{
    return text;
}

const std::string& TextRun::getTarget() const
{
    return target;
}

bool TextRun::joinsPrevious() const
{
    return joined;
}

bool TextRun::isLink() const
{
    return kind == RunTag || kind == RunMention || kind == RunLink;
}

bool TextRun::isBold() const
{
    return kind == RunBold;
}

bool TextRun::isBreak() const
{
    return kind == RunBreak;
}

bool TextRun::isEmoji() const
{
    return kind == RunEmoji;
}

int TextRun::emojiCell() const
{
    if (kind != RunEmoji || target.empty())
    {
        return -1;
    }
    int cell = 0;
    for (size_t i = 0; i < target.length(); i++)
    {
        if (target[i] < '0' || target[i] > '9')
        {
            return -1;
        }
        cell = cell * 10 + (target[i] - '0');
    }
    return cell;
}

void TextRun::place(float left, float top, float runWidth)
{
    x = left;
    y = top;
    width = runWidth;
}

float TextRun::getX() const
{
    return x;
}

float TextRun::getY() const
{
    return y;
}

float TextRun::getWidth() const
{
    return width;
}

Rectangle TextRun::boxAt(float originX, float originY, float lineHeight) const
{
    return Rectangle{ originX + x, originY + y, width, lineHeight };
}
