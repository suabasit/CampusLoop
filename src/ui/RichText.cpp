#include "ui/RichText.h"
#include "ui/TextLayout.h"

float RichText::height(const std::string& text, float width, float size, float gap)
{
    TextLayout layout;
    layout.build(text, width, size, gap);
    return layout.height();
}

void RichText::draw(const std::string& text, float x, float y, float width, float size, float gap, Color color, Color linkColor)
{
    TextLayout layout;
    layout.build(text, width, size, gap);
    layout.draw(x, y, color, linkColor);
}

bool RichText::tokenAt(const std::string& text, float x, float y, float width, float size, float gap, Vector2 point, std::string& token)
{
    TextLayout layout;
    layout.build(text, width, size, gap);
    TextRun found;
    if (!layout.hitTest(x, y, point, found))
    {
        return false;
    }
    token = found.getTarget();
    return true;
}
