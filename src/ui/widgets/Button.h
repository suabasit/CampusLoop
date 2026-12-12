#pragma once
#include <string>
#include "ui/widgets/Widget.h"

enum ButtonStyle
{
    ButtonFilled,
    ButtonOutline,
    ButtonPlain
};

class Button : public Widget
{
private:
    std::string label;
    std::string iconName;
    ButtonStyle style;
    Color tint;
    bool useTint;

    void drawInside(Color ink) const;

public:
    Button();
    Button(const std::string& text, ButtonStyle buttonStyle);

    void setLabel(const std::string& text);
    void setIcon(const std::string& name);
    void setStyle(ButtonStyle buttonStyle);
    void setTint(Color color);
    void clearTint();

    void draw() const override;
};