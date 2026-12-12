#include "ui/widgets/Modal.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

Modal::Modal()
    : open(false), title(""), message(""), requestId(0), answer(0), answerFor(0),
    yesButton("Yes", ButtonFilled), noButton("Cancel", ButtonOutline), box(Rectangle{ 0, 0, 0, 0 })
{
}

void Modal::layout()
{
    float width = static_cast<float>(Viewport::width()) - 48.0f;
    if (width > 360.0f)
    {
        width = 360.0f;
    }
    lines.clear();
    Painter::wrap(message, width - 40.0f, 17.0f, lines);
    float height = 24.0f + 26.0f + 12.0f + lines.count() * 23.0f + 20.0f + 44.0f + 20.0f;

    float x = (Viewport::width() - width) / 2.0f;
    float y = (Viewport::height() - height) / 2.0f;
    box = Rectangle{ x, y, width, height };

    float buttonWidth = (width - 40.0f - 12.0f) / 2.0f;
    float buttonY = y + height - 20.0f - 44.0f;
    noButton.setBounds(Rectangle{ x + 20.0f, buttonY, buttonWidth, 44.0f });
    yesButton.setBounds(Rectangle{ x + 20.0f + buttonWidth + 12.0f, buttonY, buttonWidth, 44.0f });
}

void Modal::show(const std::string& heading, const std::string& text, int id, const std::string& yesLabel, const std::string& noLabel)
{
    title = heading;
    message = text;
    requestId = id;
    answer = 0;
    answerFor = 0;
    yesButton.setLabel(yesLabel);
    noButton.setLabel(noLabel);
    open = true;
    layout();
}

bool Modal::isOpen() const
{
    return open;
}

int Modal::takeAnswer(int id)
{
    if (answerFor == id && answer != 0)
    {
        int result = answer;
        answer = 0;
        answerFor = 0;
        return result;
    }
    return 0;
}

void Modal::update()
{
    if (!open)
    {
        return;
    }
    layout();
    yesButton.update();
    noButton.update();

    if (yesButton.wasClicked() || IsKeyPressed(KEY_ENTER))
    {
        answer = 1;
        answerFor = requestId;
        open = false;
        return;
    }
    if (noButton.wasClicked() || IsKeyPressed(KEY_ESCAPE))
    {
        answer = 2;
        answerFor = requestId;
        open = false;
    }
}

void Modal::draw() const
{
    if (!open)
    {
        return;
    }
    Theme& theme = Theme::get();
    DrawRectangle(0, 0, Viewport::width(), Viewport::height(), Fade(BLACK, 0.5f));
    Painter::roundOutline(box, 14.0f, theme.border, theme.surface, 1.0f);
    Painter::text(title, box.x + 20.0f, box.y + 24.0f, 21.0f, theme.text);

    float y = box.y + 24.0f + 26.0f + 12.0f;
    for (int i = 0; i < lines.count(); i++)
    {
        Painter::text(lines[i], box.x + 20.0f, y, 17.0f, theme.subtext);
        y = y + 23.0f;
    }
    noButton.draw();
    yesButton.draw();
}