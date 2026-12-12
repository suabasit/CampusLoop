#include "ui/widgets/EmojiPicker.h"
#include "ui/EmojiSheet.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

namespace
{
    const int perRow = 8;
    const float padding = 8.0f;
}

EmojiPicker::EmojiPicker()
    : Widget(), picked(-1), hoveredCell(-1)
{
}

float EmojiPicker::heightFor(float width)
{
    float cell = (width - padding * 2.0f) / perRow;
    int rows = (EmojiSheet::count() + perRow - 1) / perRow;
    return rows * cell + padding * 2.0f;
}

Rectangle EmojiPicker::cellRect(int index) const
{
    float cell = (bounds.width - padding * 2.0f) / perRow;
    return Rectangle{ bounds.x + padding + (index % perRow) * cell, bounds.y + padding + (index / perRow) * cell, cell, cell };
}

int EmojiPicker::takePicked()
{
    int result = picked;
    picked = -1;
    return result;
}

void EmojiPicker::update()
{
    hoveredCell = -1;
    if (!visible || !enabled)
    {
        return;
    }
    for (int i = 0; i < EmojiSheet::count(); i++)
    {
        if (Viewport::over(cellRect(i)))
        {
            hoveredCell = i;
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                picked = i;
            }
        }
    }
}

void EmojiPicker::draw() const
{
    if (!visible)
    {
        return;
    }
    Theme& theme = Theme::get();
    Painter::roundOutline(bounds, 14.0f, theme.border, theme.surface, 1.0f);
    for (int i = 0; i < EmojiSheet::count(); i++)
    {
        Rectangle cell = cellRect(i);
        if (i == hoveredCell)
        {
            Painter::roundRect(Rectangle{ cell.x + 2.0f, cell.y + 2.0f, cell.width - 4.0f, cell.height - 4.0f }, 8.0f, Fade(theme.accent, 0.15f));
        }
        float side = cell.width * 0.7f;
        if (side > 34.0f)
        {
            side = 34.0f;
        }
        Rectangle face = Rectangle{ cell.x + (cell.width - side) / 2.0f, cell.y + (cell.height - side) / 2.0f, side, side };
        EmojiSheet::draw(i, face);
    }
}
