#pragma once
#include <string>
#include "ui/widgets/Widget.h"

class TextBox : public Widget
{
private:
    static TextBox* focused;

    std::string text;
    std::string placeholder;
    bool password;
    bool multiline;
    size_t maxLength;
    bool submitted;

    void drawSingle() const;
    void drawMulti() const;
    void drawCaret(float x, float y, float size) const;

protected:
    MouseCursor cursorKind() const override;

public:
    TextBox();
    ~TextBox();

    void setPlaceholder(const std::string& value);
    void setPassword(bool value);
    void setMultiline(bool value);
    void setMaxLength(size_t value);
    void setText(const std::string& value);
    const std::string& getText() const;
    void clear();

    void focus();
    bool isFocused() const;
    bool wasSubmitted() const;
    static void clearFocus();

    void update() override;
    void draw() const override;
};