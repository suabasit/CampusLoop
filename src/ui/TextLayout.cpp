#include "ui/TextLayout.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/TextParser.h"
#include "ui/EmojiSheet.h"

namespace
{
    void addPiece(List<TextRun>& pieces, RunKind kind, const std::string& text, const std::string& target, bool& first)
    {
        if (text.empty())
        {
            return;
        }
        pieces.add(TextRun(kind, text, target, !first));
        first = false;
    }

    bool startsWith(const std::string& text, const std::string& prefix)
    {
        if (text.length() <= prefix.length())
        {
            return false;
        }
        return TextParser::toLower(text.substr(0, prefix.length())) == prefix;
    }
}

TextLayout::TextLayout()
    : size(16.0f), gap(4.0f), maxWidth(100.0f), lines(0)
{
}

bool TextLayout::isWebAddress(const std::string& word)
{
    return startsWith(word, "http://") || startsWith(word, "https://") || startsWith(word, "www.");
}

bool TextLayout::isTrailingMark(char c)
{
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':' || c == ')' || c == '"' || c == '\'';
}

bool TextLayout::matchEmoji(const std::string& word, size_t at, int& cell, size_t& used)
{
    if (word[at] == ':')
    {
        size_t close = word.find(':', at + 1);
        if (close == std::string::npos || close == at + 1 || close - at - 1 > 20)
        {
            return false;
        }
        std::string name = word.substr(at + 1, close - at - 1);
        for (size_t i = 0; i < name.length(); i++)
        {
            char c = name[i];
            bool allowed = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
            if (!allowed)
            {
                return false;
            }
        }
        cell = EmojiSheet::findByName(name);
        if (cell == -1)
        {
            return false;
        }
        used = close - at + 1;
        return true;
    }

    unsigned char lead = static_cast<unsigned char>(word[at]);
    size_t length = 0;
    int code = 0;
    if (lead >= 0xF0 && lead <= 0xF7)
    {
        length = 4;
        code = lead & 0x07;
    }
    else if (lead >= 0xE0)
    {
        length = 3;
        code = lead & 0x0F;
    }
    else if (lead >= 0xC0)
    {
        length = 2;
        code = lead & 0x1F;
    }
    if (length == 0 || at + length > word.length())
    {
        return false;
    }
    for (size_t i = 1; i < length; i++)
    {
        code = (code << 6) | (static_cast<unsigned char>(word[at + i]) & 0x3F);
    }
    cell = EmojiSheet::findByCode(code);
    if (cell == -1)
    {
        return false;
    }
    used = length;
    while (at + used < word.length())
    {
        if (word.compare(at + used, 3, "\xEF\xB8\x8F") == 0)
        {
            used = used + 3;
            continue;
        }
        if (at + used + 4 <= word.length() && word.compare(at + used, 3, "\xF0\x9F\x8F") == 0)
        {
            unsigned char last = static_cast<unsigned char>(word[at + used + 3]);
            if (last >= 0xBB && last <= 0xBF)
            {
                used = used + 4;
                continue;
            }
        }
        break;
    }
    return true;
}

void TextLayout::splitWord(const std::string& word, bool bold, List<TextRun>& pieces)
{
    bool first = true;
    int alias = EmojiSheet::findAlias(word);
    if (alias != -1)
    {
        pieces.add(TextRun(RunEmoji, word, std::to_string(alias), false));
        return;
    }
    std::string text = "";
    size_t at = 0;
    while (at < word.length())
    {
        int cell = -1;
        size_t used = 0;
        if (matchEmoji(word, at, cell, used))
        {
            classifyText(text, bold, pieces, first);
            text = "";
            pieces.add(TextRun(RunEmoji, word.substr(at, used), std::to_string(cell), !first));
            first = false;
            at = at + used;
            continue;
        }
        text += word[at];
        at++;
    }
    classifyText(text, bold, pieces, first);
}

void TextLayout::classifyText(const std::string& word, bool bold, List<TextRun>& pieces, bool& first)
{
    if (word.empty())
    {
        return;
    }
    RunKind plainKind = RunPlain;
    if (bold)
    {
        plainKind = RunBold;
    }
    int length = static_cast<int>(word.length());

    if (isWebAddress(word))
    {
        int end = length;
        while (end > 0 && isTrailingMark(word[end - 1]))
        {
            end--;
        }
        std::string address = word.substr(0, end);
        std::string target = address;
        if (startsWith(address, "www."))
        {
            target = "https://" + address;
        }
        addPiece(pieces, RunLink, address, target, first);
        addPiece(pieces, plainKind, word.substr(end), "", first);
        return;
    }

    int from = 0;
    int begin = 0;
    int end = 0;
    while (TextParser::nextToken(word, from, begin, end))
    {
        addPiece(pieces, plainKind, word.substr(from, begin - from), "", first);
        std::string token = word.substr(begin, end - begin);
        RunKind kind = RunMention;
        if (token[0] == '#')
        {
            kind = RunTag;
        }
        addPiece(pieces, kind, token, token, first);
        from = end;
    }
    if (from < length)
    {
        addPiece(pieces, plainKind, word.substr(from), "", first);
    }
}

void TextLayout::splitText(const std::string& text, List<TextRun>& pieces)
{
    bool bold = false;
    std::string word = "";
    size_t total = text.length();
    for (size_t i = 0; i <= total; i++)
    {
        char c = ' ';
        if (i < total)
        {
            c = text[i];
        }
        if (c != ' ' && c != '\n' && c != '\t')
        {
            word += c;
            continue;
        }
        if (!word.empty())
        {
            bool closing = false;
            if (!bold && word.length() > 1 && word[0] == '*')
            {
                bold = true;
                word = word.substr(1);
            }
            if (bold && word.length() > 1 && word[word.length() - 1] == '*')
            {
                word = word.substr(0, word.length() - 1);
                closing = true;
            }
            splitWord(word, bold, pieces);
            if (closing)
            {
                bold = false;
            }
            word = "";
        }
        if (c == '\n')
        {
            pieces.add(TextRun(RunBreak, "", "", false));
        }
    }
}

float TextLayout::pieceWidth(const TextRun& piece) const
{
    if (piece.isEmoji())
    {
        return size * 1.25f;
    }
    return Painter::width(piece.getText(), size, piece.isBold());
}

float TextLayout::wordWidth(const List<TextRun>& pieces, int first) const
{
    float total = pieceWidth(pieces[first]);
    for (int i = first + 1; i < pieces.count(); i++)
    {
        if (!pieces[i].joinsPrevious() || pieces[i].isBreak())
        {
            break;
        }
        total = total + pieceWidth(pieces[i]);
    }
    return total;
}

void TextLayout::newLine(float& cursor)
{
    lines++;
    cursor = 0.0f;
}

void TextLayout::breakLong(const TextRun& piece, float& cursor)
{
    const std::string& text = piece.getText();
    std::string part = "";
    for (size_t i = 0; i < text.length(); i++)
    {
        std::string longer = part + text[i];
        if (!part.empty() && cursor + Painter::width(longer, size) > maxWidth)
        {
            TextRun chunk(piece.getKind(), part, piece.getTarget(), true);
            float partWidth = Painter::width(part, size);
            chunk.place(cursor, (lines - 1) * (size + gap), partWidth);
            runs.add(chunk);
            newLine(cursor);
            part = "";
            longer = std::string(1, text[i]);
        }
        part = longer;
    }
    if (!part.empty())
    {
        TextRun chunk(piece.getKind(), part, piece.getTarget(), true);
        float partWidth = Painter::width(part, size);
        chunk.place(cursor, (lines - 1) * (size + gap), partWidth);
        runs.add(chunk);
        cursor = cursor + partWidth;
    }
}

void TextLayout::addPlaced(const TextRun& piece, float& cursor)
{
    float wide = pieceWidth(piece);
    if (cursor > 0.0f && cursor + wide > maxWidth)
    {
        newLine(cursor);
    }
    if (wide > maxWidth && !piece.isEmoji())
    {
        breakLong(piece, cursor);
        return;
    }
    TextRun placed = piece;
    placed.place(cursor, (lines - 1) * (size + gap), wide);
    runs.add(placed);
    cursor = cursor + wide;
}

void TextLayout::build(const std::string& text, float width, float textSize, float lineGap)
{
    runs.clear();
    size = textSize;
    gap = lineGap;
    maxWidth = width;
    if (maxWidth < size)
    {
        maxWidth = size;
    }
    lines = 0;

    List<TextRun> pieces;
    splitText(text, pieces);
    if (pieces.isEmpty())
    {
        return;
    }

    lines = 1;
    float cursor = 0.0f;
    float space = Painter::width(" ", size);
    for (int i = 0; i < pieces.count(); i++)
    {
        const TextRun& piece = pieces[i];
        if (piece.isBreak())
        {
            newLine(cursor);
            continue;
        }
        if (!piece.joinsPrevious() && cursor > 0.0f)
        {
            if (cursor + space + wordWidth(pieces, i) > maxWidth)
            {
                newLine(cursor);
            }
            else
            {
                cursor = cursor + space;
            }
        }
        addPlaced(piece, cursor);
    }
}

int TextLayout::runCount() const
{
    return runs.count();
}

const TextRun& TextLayout::runAt(int index) const
{
    return runs[index];
}

int TextLayout::lineCount() const
{
    return lines;
}

float TextLayout::height() const
{
    return lines * (size + gap);
}

float TextLayout::widest() const
{
    float result = 0.0f;
    for (int i = 0; i < runs.count(); i++)
    {
        float right = runs[i].getX() + runs[i].getWidth();
        if (right > result)
        {
            result = right;
        }
    }
    return result;
}

void TextLayout::draw(float x, float y, Color color, Color linkColor) const
{
    for (int i = 0; i < runs.count(); i++)
    {
        const TextRun& run = runs[i];
        float left = x + run.getX();
        float top = y + run.getY();
        if (run.isEmoji())
        {
            float side = size * 1.15f;
            Rectangle box = Rectangle{ left + size * 0.05f, top - size * 0.06f, side, side };
            if (!EmojiSheet::draw(run.emojiCell(), box))
            {
                Painter::text(run.getText(), left, top, size, color);
            }
            continue;
        }
        Color ink = color;
        if (run.isLink())
        {
            ink = linkColor;
        }
        Painter::text(run.getText(), left, top, size, ink, run.isBold());
        if (run.isLink() && Viewport::over(run.boxAt(x, y, size + gap)))
        {
            DrawRectangle(static_cast<int>(left), static_cast<int>(top + size + 1.0f), static_cast<int>(run.getWidth()), 1, linkColor);
        }
    }
}

bool TextLayout::hitTest(float x, float y, Vector2 point, TextRun& found) const
{
    for (int i = 0; i < runs.count(); i++)
    {
        const TextRun& run = runs[i];
        if (!run.isLink())
        {
            continue;
        }
        if (CheckCollisionPointRec(point, run.boxAt(x, y, size + gap)))
        {
            found = run;
            return true;
        }
    }
    return false;
}
