#include "ui/forms/EventForm.h"
#include "models/PostFactory.h"
#include "core/Time.h"
#include "core/Exceptions.h"
#include "core/Theme.h"
#include "ui/Painter.h"

EventForm::EventForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator)
{
    titleBox.setMaxLength(60);
    titleBox.setPlaceholder("Event title");
    dateBox.setMaxLength(10);
    dateBox.setPlaceholder("2026-12-05");
    timeBox.setMaxLength(5);
    timeBox.setPlaceholder("18:30");
    venueBox.setMaxLength(60);
    venueBox.setPlaceholder("Where is it?");
    descBox.setMultiline(true);
    descBox.setMaxLength(200);
    descBox.setPlaceholder("What is it about? Use #tags and @names");
}

void EventForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    float half = (newWidth - 24.0f - 8.0f) / 2.0f;
    titleBox.setBounds(Rectangle{ 12.0f, y + 22.0f, newWidth - 24.0f, 44.0f });
    dateBox.setBounds(Rectangle{ 12.0f, y + 98.0f, half, 44.0f });
    timeBox.setBounds(Rectangle{ 12.0f + half + 8.0f, y + 98.0f, half, 44.0f });
    venueBox.setBounds(Rectangle{ 12.0f, y + 174.0f, newWidth - 24.0f, 44.0f });
    descBox.setBounds(Rectangle{ 12.0f, y + 250.0f, newWidth - 24.0f, 110.0f });
}

float EventForm::getHeight() const
{
    return 250.0f + 110.0f + 34.0f;
}

void EventForm::update()
{
    titleBox.update();
    dateBox.update();
    timeBox.update();
    venueBox.update();
    descBox.update();
}

void EventForm::draw() const
{
    float half = (width - 24.0f - 8.0f) / 2.0f;
    drawLabel("Title", originY);
    titleBox.draw();
    drawLabel("Date (year-month-day)", originY + 76.0f);
    Painter::text("Time (24 hour)", 12.0f + half + 8.0f, originY + 76.0f, 14.0f, Theme::get().subtext);
    dateBox.draw();
    timeBox.draw();
    drawLabel("Venue", originY + 152.0f);
    venueBox.draw();
    drawLabel("Description", originY + 228.0f);
    descBox.draw();
    drawCounter(descBox.getText().length(), 200, originY + 250.0f + 110.0f + 8.0f);
}

Post* EventForm::build()
{
    Time when;
    if (!Time::parse(dateBox.getText(), timeBox.getText(), when))
    {
        throw ValidationException("Date must look like 2026-12-05 and time like 18:30");
    }
    return PostFactory::makeEvent(app.currentId(), titleBox.getText(), descBox.getText(), venueBox.getText(), when);
}

void EventForm::reset()
{
    titleBox.clear();
    dateBox.clear();
    timeBox.clear();
    venueBox.clear();
    descBox.clear();
}
