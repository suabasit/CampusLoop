#pragma once
#include "ui/widgets/Widget.h"

class EmojiPicker : public Widget
{
private:
    int picked;
    int hoveredCell;

    Rectangle cellRect(int index) const;

public:
    EmojiPicker();

    static float heightFor(float width);
    int takePicked();

    void update() override;
    void draw() const override;
};
