#include "ui/widgets/ContextMenu.h"
#include "ui/widgets/Widget.h"
#include "ui/screens/ScreenManager.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float menuWidth = 210.0f;
    const float rowHeight = 44.0f;
    const float padding = 6.0f;
}

ContextMenu::ContextMenu()
    : open(false), app(nullptr), postId(0), anchor(Vector2{ 0.0f, 0.0f })
{
}

void ContextMenu::show(AppContext& context, int id, const List<const PostAction*>& actions, Vector2 at)
{
    app = &context;
    postId = id;
    items = actions;
    anchor = at;
    open = !items.isEmpty();
}

void ContextMenu::close()
{
    open = false;
    items.clear();
    app = nullptr;
    postId = 0;
}

bool ContextMenu::isOpen() const
{
    return open;
}

Rectangle ContextMenu::boxRect() const
{
    float height = items.count() * rowHeight + padding * 2.0f;
    float x = anchor.x;
    float y = anchor.y;
    float right = static_cast<float>(Viewport::width()) - 8.0f;
    float bottom = static_cast<float>(Viewport::height()) - 8.0f;
    if (x + menuWidth > right)
    {
        x = right - menuWidth;
    }
    if (x < 8.0f)
    {
        x = 8.0f;
    }
    if (y + height > bottom)
    {
        y = anchor.y - height;
    }
    if (y < 8.0f)
    {
        y = 8.0f;
    }
    return Rectangle{ x, y, menuWidth, height };
}

Rectangle ContextMenu::rowRect(int index) const
{
    Rectangle box = boxRect();
    return Rectangle{ box.x, box.y + padding + index * rowHeight, box.width, rowHeight };
}

void ContextMenu::update(ScreenManager& nav)
{
    if (!open)
    {
        return;
    }
    if (IsKeyPressed(KEY_ESCAPE))
    {
        close();
        return;
    }

    bool left = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool right = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    for (int i = 0; i < items.count(); i++)
    {
        if (!Viewport::over(rowRect(i)))
        {
            continue;
        }
        Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
        if (!left)
        {
            return;
        }
        const PostAction* chosen = items[i];
        AppContext* context = app;
        int id = postId;
        close();
        try
        {
            chosen->run(*context, nav, id);
        }
        catch (const AppException& problem)
        {
            nav.say(problem.what());
        }
        return;
    }
    if (left || right)
    {
        close();
    }
}

void ContextMenu::draw() const
{
    if (!open)
    {
        return;
    }
    Theme& theme = Theme::get();
    Rectangle box = boxRect();
    Rectangle shadow = Rectangle{ box.x + 2.0f, box.y + 4.0f, box.width, box.height };
    Painter::roundRect(shadow, 12.0f, Fade(BLACK, 0.18f));
    Painter::roundOutline(box, 12.0f, theme.border, theme.surface, 1.0f);

    for (int i = 0; i < items.count(); i++)
    {
        Rectangle row = rowRect(i);
        if (Viewport::over(row))
        {
            Rectangle highlight = Rectangle{ row.x + 4.0f, row.y + 2.0f, row.width - 8.0f, row.height - 4.0f };
            Painter::roundRect(highlight, 8.0f, Fade(theme.accent, 0.12f));
        }
        Color ink = theme.text;
        if (items[i]->isDanger())
        {
            ink = theme.danger;
        }
        Painter::text(items[i]->label(), row.x + 16.0f, row.y + 13.0f, 16.0f, ink);
    }
}
