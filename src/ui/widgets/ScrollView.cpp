#include "ui/widgets/ScrollView.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Platform.h"

ScrollView::ScrollView()
    : Widget(), offset(0.0f), contentHeight(0.0f)
{
}

MouseCursor ScrollView::cursorKind() const
{
    return MOUSE_CURSOR_DEFAULT;
}

void ScrollView::clampOffset()
{
    float most = contentHeight - bounds.height;
    if (most < 0.0f)
    {
        most = 0.0f;
    }
    if (offset > most)
    {
        offset = most;
    }
    if (offset < 0.0f)
    {
        offset = 0.0f;
    }
}

void ScrollView::setContentHeight(float value)
{
    contentHeight = value;
    clampOffset();
}

float ScrollView::getContentHeight() const
{
    return contentHeight;
}

float ScrollView::scrollY() const
{
    return offset;
}

void ScrollView::scrollToTop()
{
    offset = 0.0f;
}

void ScrollView::scrollTo(float value)
{
    offset = value;
    clampOffset();
}

bool ScrollView::isNearBottom(float margin) const
{
    return offset + bounds.height + margin >= contentHeight;
}

void ScrollView::beginClip() const
{
    Viewport::beginScissor(bounds);
}

void ScrollView::endClip() const
{
    Viewport::endScissor();
}

void ScrollView::beginInput() const
{
    Viewport::setClip(bounds);
}

void ScrollView::endInput() const
{
    Viewport::clearClip();
}

void ScrollView::update()
{
    Widget::update();
    if (!hovered)
    {
        return;
    }
    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f)
    {
        offset = offset - wheel * 48.0f;
    }
    offset = offset - Platform::takeTouchScroll();
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN))
    {
        offset = offset + 40.0f;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP))
    {
        offset = offset - 40.0f;
    }
    if (IsKeyPressed(KEY_PAGE_DOWN))
    {
        offset = offset + bounds.height * 0.8f;
    }
    if (IsKeyPressed(KEY_PAGE_UP))
    {
        offset = offset - bounds.height * 0.8f;
    }
    clampOffset();
}

void ScrollView::draw() const
{
    if (!visible || contentHeight <= bounds.height)
    {
        return;
    }
    float trackHeight = bounds.height - 8.0f;
    float barHeight = trackHeight * bounds.height / contentHeight;
    if (barHeight < 24.0f)
    {
        barHeight = 24.0f;
    }
    float most = contentHeight - bounds.height;
    float ratio = 0.0f;
    if (most > 0.0f)
    {
        ratio = offset / most;
    }
    float barY = bounds.y + 4.0f + (trackHeight - barHeight) * ratio;
    Rectangle bar = Rectangle{ bounds.x + bounds.width - 6.0f, barY, 4.0f, barHeight };
    Painter::roundRect(bar, 2.0f, Fade(Theme::get().subtext, 0.45f));
}