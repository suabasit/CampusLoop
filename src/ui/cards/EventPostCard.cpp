#include "ui/cards/EventPostCard.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/EventPost.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float buttonHeight = 38.0f;
}

EventPostCard::EventPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

bool EventPostCard::opensDetailFromBody() const
{
    return false;
}

float EventPostCard::headHeight(float width) const
{
    EventPost* event = static_cast<EventPost*>(findPost());
    if (event == nullptr)
    {
        return 0.0f;
    }
    List<std::string> lines;
    Painter::wrap(event->getTitle(), width - 24.0f - 28.0f, 20.0f, lines);
    return 40.0f + lines.count() * 24.0f + 6.0f + 22.0f + 22.0f + 10.0f;
}

float EventPostCard::bodyHeight(float width) const
{
    return 4.0f + headHeight(width) + buttonHeight + 16.0f;
}

Rectangle EventPostCard::answerRect(Rectangle area, int answer) const
{
    float each = (area.width - 24.0f - 16.0f) / 3.0f;
    float y = area.y + 4.0f + headHeight(area.width);
    return Rectangle{ 12.0f + answer * (each + 8.0f), y, each, buttonHeight };
}

void EventPostCard::answer(int choice)
{
    try
    {
        app.actions.respondEvent(app.currentId(), postId, choice);
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}

bool EventPostCard::updateBody(Rectangle area, bool pressed)
{
    EventPost* event = static_cast<EventPost*>(findPost());
    if (event == nullptr || event->hasEnded())
    {
        return false;
    }
    for (int i = 0; i < EventPost::answerCount(); i++)
    {
        if (!Viewport::over(answerRect(area, i)))
        {
            continue;
        }
        Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
        if (pressed)
        {
            answer(i);
            return true;
        }
    }
    return false;
}

void EventPostCard::drawBody(Rectangle area) const
{
    EventPost* event = static_cast<EventPost*>(findPost());
    if (event == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    Rectangle panel = Rectangle{ 12.0f, area.y + 4.0f, area.width - 24.0f, headHeight(area.width) - 8.0f };
    Painter::roundRect(panel, 12.0f, Fade(theme.accent, 0.10f));

    Painter::icon("calendar", Rectangle{ panel.x + 14.0f, panel.y + 10.0f, 22.0f, 22.0f }, theme.accent);
    Painter::text("EVENT", panel.x + 44.0f, panel.y + 14.0f, 14.0f, theme.accent);
    if (event->hasEnded())
    {
        float endedWidth = Painter::width("Ended", 14.0f);
        Painter::text("Ended", panel.x + panel.width - endedWidth - 14.0f, panel.y + 14.0f, 14.0f, theme.subtext);
    }

    float y = panel.y + 40.0f;
    float used = Painter::drawWrapped(event->getTitle(), panel.x + 14.0f, y, panel.width - 28.0f, 20.0f, theme.text, 4.0f);
    y = y + used + 6.0f;
    std::string when = event->getStartsAt().toDateString() + " at " + event->getStartsAt().toClockString();
    Painter::text(Painter::fitted(when, 15.0f, panel.width - 28.0f), panel.x + 14.0f, y, 15.0f, theme.text);
    Painter::text(Painter::fitted("Venue: " + event->getVenue(), 15.0f, panel.width - 28.0f), panel.x + 14.0f, y + 22.0f, 15.0f, theme.subtext);

    int mine = event->answerOf(app.currentId());
    for (int i = 0; i < EventPost::answerCount(); i++)
    {
        Rectangle box = answerRect(area, i);
        std::string label = EventPost::answerName(i) + " " + std::to_string(event->countFor(i));
        if (mine == i)
        {
            Painter::roundRect(box, 10.0f, theme.accent);
            Painter::textCentered(label, box, 15.0f, WHITE);
        }
        else if (event->hasEnded())
        {
            Painter::roundOutline(box, 10.0f, theme.border, theme.surface, 1.5f);
            Painter::textCentered(label, box, 15.0f, theme.subtext);
        }
        else
        {
            Painter::roundOutline(box, 10.0f, theme.border, theme.surface, 1.5f);
            Painter::textCentered(label, box, 15.0f, theme.text);
        }
    }
}
