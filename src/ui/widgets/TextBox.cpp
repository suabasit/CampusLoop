#include "ui/widgets/TextBox.h"
#include "ui/EmojiSheet.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/List.h"
#include <cmath>

TextBox* TextBox::focused = nullptr;

TextBox::TextBox()
    : Widget(), text(""), placeholder(""), password(false), multiline(false), maxLength(60), submitted(false)
{
}

TextBox::~TextBox()
{
    if (focused == this)
    {
        focused = nullptr;
    }
}

MouseCursor TextBox::cursorKind() const
{
    return MOUSE_CURSOR_IBEAM;
}

void TextBox::setPlaceholder(const std::string& value)
{
    placeholder = value;
}

void TextBox::setPassword(bool value)
{
    password = value;
}

void TextBox::setMultiline(bool value)
{
    multiline = value;
}

void TextBox::setMaxLength(size_t value)
{
    maxLength = value;
}

void TextBox::setText(const std::string& value)
{
    text = value;
    if (text.length() > maxLength)
    {
        text = text.substr(0, maxLength);
    }
}

const std::string& TextBox::getText() const
{
    return text;
}

void TextBox::clear()
{
    text = "";
}

void TextBox::focus()
{
    focused = this;
}

bool TextBox::isFocused() const
{
    return focused == this;
}

bool TextBox::wasSubmitted() const
{
    return submitted;
}

void TextBox::clearFocus()
{
    focused = nullptr;
}

void TextBox::update()
{
    Widget::update();
    submitted = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (hovered)
        {
            focused = this;
        }
        else if (focused == this)
        {
            focused = nullptr;
        }
    }
    if (focused != this)
    {
        return;
    }

    int key = GetCharPressed();
    while (key > 0)
    {
        if (key >= 32 && key <= 126 && text.length() < maxLength)
        {
            text += static_cast<char>(key);
        }
        else if (key > 126 && !password)
        {
            int cell = EmojiSheet::findByCode(key);
            std::string code = "";
            if (cell != -1)
            {
                code = ":" + EmojiSheet::nameAt(cell) + ":";
            }
            else if (key >= 160 && key <= 255)
            {
                int length = 0;
                const char* bytes = CodepointToUTF8(key, &length);
                code.assign(bytes, static_cast<size_t>(length));
            }
            if (text.length() + code.length() <= maxLength)
            {
                text += code;
            }
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE))
    {
        while (text.length() > 1 && (static_cast<unsigned char>(text.back()) & 0xC0) == 0x80)
        {
            text.pop_back();
        }
        if (!text.empty())
        {
            text.pop_back();
        }
    }

    bool control = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    if (control && IsKeyPressed(KEY_V))
    {
        const char* pasted = GetClipboardText();
        if (pasted != nullptr)
        {
            for (int i = 0; pasted[i] != '\0'; i++)
            {
                bool allowed = pasted[i] >= 32 && pasted[i] <= 126;
                if (multiline && pasted[i] == '\n')
                {
                    allowed = true;
                }
                if (allowed && text.length() < maxLength)
                {
                    text += pasted[i];
                }
            }
        }
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
    {
        if (multiline)
        {
            if (text.length() < maxLength)
            {
                text += '\n';
            }
        }
        else
        {
            submitted = true;
        }
    }
}

void TextBox::drawCaret(float x, float y, float size) const
{
    if (focused == this && std::fmod(GetTime(), 1.0) < 0.5)
    {
        DrawRectangle(static_cast<int>(x), static_cast<int>(y), 2, static_cast<int>(size), Theme::get().accent);
    }
}

void TextBox::drawSingle() const
{
    Theme& theme = Theme::get();
    float pad = 12.0f;
    float size = 18.0f;
    float textY = bounds.y + (bounds.height - size) / 2.0f;

    std::string shown = text;
    if (password)
    {
        shown = std::string(text.length(), '*');
    }

    float caretX = bounds.x + pad;
    if (shown.empty())
    {
        Painter::text(placeholder, bounds.x + pad, textY, size, theme.subtext);
    }
    else
    {
        float room = bounds.width - pad * 2.0f;
        while (shown.length() > 1 && Painter::width(shown, size) > room)
        {
            shown.erase(0, Painter::characterLength(shown, 0));
        }
        Painter::text(shown, bounds.x + pad, textY, size, theme.text);
        caretX = caretX + Painter::width(shown, size) + 1.0f;
    }
    drawCaret(caretX, textY, size);
}

void TextBox::drawMulti() const
{
    Theme& theme = Theme::get();
    float pad = 12.0f;
    float size = 17.0f;
    float gap = 4.0f;
    float top = bounds.y + 10.0f;

    if (text.empty())
    {
        Painter::text(Painter::fitted(placeholder, size, bounds.width - pad * 2.0f), bounds.x + pad, top, size, theme.subtext);
        drawCaret(bounds.x + pad, top, size);
        return;
    }

    List<std::string> lines;
    Painter::wrap(text, bounds.width - pad * 2.0f, size, lines);
    if (text.back() == '\n')
    {
        lines.add("");
    }
    int fit = static_cast<int>((bounds.height - 16.0f) / (size + gap));
    if (fit < 1)
    {
        fit = 1;
    }
    int start = 0;
    if (lines.count() > fit)
    {
        start = lines.count() - fit;
    }
    for (int i = start; i < lines.count(); i++)
    {
        Painter::text(lines[i], bounds.x + pad, top + (i - start) * (size + gap), size, theme.text);
    }
    int last = lines.count() - 1;
    float caretX = bounds.x + pad + Painter::width(lines[last], size) + 1.0f;
    drawCaret(caretX, top + (last - start) * (size + gap), size);
}

void TextBox::draw() const
{
    if (!visible)
    {
        return;
    }
    Theme& theme = Theme::get();
    Color edge = theme.border;
    if (focused == this)
    {
        edge = theme.accent;
    }
    Painter::roundOutline(bounds, 8.0f, edge, theme.surface, 1.5f);
    if (multiline)
    {
        drawMulti();
    }
    else
    {
        drawSingle();
    }
}
