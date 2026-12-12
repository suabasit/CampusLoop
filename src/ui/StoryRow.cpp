#include "ui/StoryRow.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "ui/widgets/Avatar.h"
#include "ui/widgets/Widget.h"
#include "core/Theme.h"
#include "core/Time.h"

namespace
{
    const float slotWidth = 78.0f;
    const float sidePad = 8.0f;
    const float circleSide = 66.0f;
}

StoryRow::StoryRow(AppContext& context)
    : app(context), knownStamp(-1), knownUser(-1), nextCheck(0.0), top(0.0f), width(0.0f), shift(0.0f)
{
}

void StoryRow::refresh()
{
    authors.clear();
    int me = app.currentId();
    authors.add(me);

    List<int> following;
    app.users.getFollowing(me, following);
    Time now = Time::now();
    List<int> seenOnes;
    for (int i = 0; i < following.count(); i++)
    {
        int other = following[i];
        if (other == me || !app.rules.showInStoryRow(me, other))
        {
            continue;
        }
        if (!app.stories.hasActive(other, now))
        {
            continue;
        }
        if (app.stories.hasUnseen(other, me, now))
        {
            authors.add(other);
        }
        else
        {
            seenOnes.add(other);
        }
    }
    for (int i = 0; i < seenOnes.count(); i++)
    {
        authors.add(seenOnes[i]);
    }

    knownStamp = app.stories.changeStamp();
    knownUser = me;
    nextCheck = GetTime() + 1.0;
    clampShift();
}

void StoryRow::refreshIfNeeded()
{
    if (app.stories.changeStamp() != knownStamp || app.currentId() != knownUser || GetTime() >= nextCheck)
    {
        refresh();
    }
}

float StoryRow::contentWidth() const
{
    return sidePad * 2.0f + authors.count() * slotWidth;
}

float StoryRow::maxShift(float rowWidth) const
{
    float extra = contentWidth() - rowWidth;
    if (extra < 0.0f)
    {
        return 0.0f;
    }
    return extra;
}

void StoryRow::clampShift()
{
    float limit = maxShift(width);
    if (shift > limit)
    {
        shift = limit;
    }
    if (shift < 0.0f)
    {
        shift = 0.0f;
    }
}

Rectangle StoryRow::circleRect(int index, float y) const
{
    float x = sidePad + index * slotWidth - shift + (slotWidth - circleSide) / 2.0f;
    return Rectangle{ x, y + 10.0f, circleSide, circleSide };
}

Rectangle StoryRow::addRect(float y) const
{
    Rectangle circle = circleRect(0, y);
    return Rectangle{ circle.x + circleSide - 22.0f, circle.y + circleSide - 22.0f, 24.0f, 24.0f };
}

Rectangle StoryRow::leftArrow(float y) const
{
    return Rectangle{ 4.0f, y + 30.0f, 28.0f, 28.0f };
}

Rectangle StoryRow::rightArrow(float y, float rowWidth) const
{
    return Rectangle{ rowWidth - 32.0f, y + 30.0f, 28.0f, 28.0f };
}

void StoryRow::place(float y, float rowWidth)
{
    top = y;
    width = rowWidth;
    clampShift();
}

bool StoryRow::handleArrows()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return false;
    }
    if (shift > 0.0f && Viewport::over(leftArrow(top)))
    {
        shift = shift - slotWidth * 3.0f;
        clampShift();
        return true;
    }
    if (shift < maxShift(width) && Viewport::over(rightArrow(top, width)))
    {
        shift = shift + slotWidth * 3.0f;
        clampShift();
        return true;
    }
    return false;
}

bool StoryRow::addPressed() const
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return false;
    }
    return Viewport::over(addRect(top));
}

int StoryRow::pressedIndex() const
{
    for (int i = 0; i < authors.count(); i++)
    {
        if (Viewport::over(circleRect(i, top)))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                return i;
            }
        }
    }
    return -1;
}

int StoryRow::authorCount() const
{
    return authors.count();
}

int StoryRow::authorAt(int index) const
{
    return authors[index];
}

bool StoryRow::hasStories(int index) const
{
    return app.stories.hasActive(authors[index], Time::now());
}

void StoryRow::collectWatchable(List<int>& result) const
{
    for (int i = 0; i < authors.count(); i++)
    {
        if (hasStories(i))
        {
            result.add(authors[i]);
        }
    }
}

void StoryRow::draw(float y, float rowWidth) const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(y), static_cast<int>(rowWidth), static_cast<int>(height), theme.surface);
    DrawRectangle(0, static_cast<int>(y + height) - 1, static_cast<int>(rowWidth), 1, theme.border);

    int me = app.currentId();
    Time now = Time::now();
    for (int i = 0; i < authors.count(); i++)
    {
        Rectangle circle = circleRect(i, y);
        if (circle.x + circle.width < 0.0f || circle.x > rowWidth)
        {
            continue;
        }
        Account* person = app.users.findById(authors[i]);
        if (person == nullptr)
        {
            continue;
        }
        Vector2 center = Vector2{ circle.x + circleSide / 2.0f, circle.y + circleSide / 2.0f };
        bool active = app.stories.hasActive(authors[i], now);
        bool unseen = app.stories.hasUnseen(authors[i], me, now);
        if (active && unseen)
        {
            DrawRing(center, circleSide / 2.0f - 1.0f, circleSide / 2.0f + 2.0f, 0.0f, 360.0f, 48, theme.accent);
        }
        else if (active)
        {
            DrawRing(center, circleSide / 2.0f - 0.5f, circleSide / 2.0f + 1.0f, 0.0f, 360.0f, 48, theme.subtext);
        }

        Avatar face(app.images);
        face.setBounds(Rectangle{ circle.x + 4.0f, circle.y + 4.0f, circleSide - 8.0f, circleSide - 8.0f });
        face.setSource(person->getAvatarName(), person->getDisplayName());
        face.setMaskColor(theme.surface);
        face.draw();

        std::string name = person->getDisplayName();
        Color ink = theme.text;
        if (i == 0)
        {
            name = "Your story";
            Rectangle plus = addRect(y);
            Vector2 middle = Vector2{ plus.x + plus.width / 2.0f, plus.y + plus.height / 2.0f };
            DrawCircleV(middle, plus.width / 2.0f + 2.0f, theme.surface);
            DrawCircleV(middle, plus.width / 2.0f, theme.accent);
            Painter::icon("plus", Rectangle{ plus.x + 4.0f, plus.y + 4.0f, plus.width - 8.0f, plus.height - 8.0f }, WHITE);
        }
        else if (!unseen)
        {
            ink = theme.subtext;
        }
        Rectangle label = Rectangle{ circle.x - 6.0f, circle.y + circleSide + 6.0f, circleSide + 12.0f, 16.0f };
        Painter::textCentered(Painter::fitted(name, 12.0f, label.width), label, 12.0f, ink);
    }

    if (shift > 0.0f)
    {
        Rectangle arrow = leftArrow(y);
        DrawCircleV(Vector2{ arrow.x + 14.0f, arrow.y + 14.0f }, 14.0f, Fade(theme.background, 0.95f));
        Painter::icon("back", Rectangle{ arrow.x + 5.0f, arrow.y + 5.0f, 18.0f, 18.0f }, theme.text);
    }
    if (shift < maxShift(rowWidth))
    {
        Rectangle arrow = rightArrow(y, rowWidth);
        DrawCircleV(Vector2{ arrow.x + 14.0f, arrow.y + 14.0f }, 14.0f, Fade(theme.background, 0.95f));
        Painter::icon("forward", Rectangle{ arrow.x + 5.0f, arrow.y + 5.0f, 18.0f, 18.0f }, theme.text);
    }
}
