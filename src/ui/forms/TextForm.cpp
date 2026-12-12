#include "ui/forms/TextForm.h"
#include "models/PostFactory.h"

TextForm::TextForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator)
{
    box.setMultiline(true);
    box.setMaxLength(200);
    box.setPlaceholder("What is on your mind? Use #tags and @names");
}

void TextForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    box.setBounds(Rectangle{ 12.0f, y + 24.0f, newWidth - 24.0f, 180.0f });
}

float TextForm::getHeight() const
{
    return 24.0f + 180.0f + 34.0f;
}

void TextForm::update()
{
    box.update();
}

void TextForm::draw() const
{
    drawLabel("Text post", originY);
    box.draw();
    drawCounter(box.getText().length(), 200, originY + 24.0f + 180.0f + 8.0f);
}

Post* TextForm::build()
{
    return PostFactory::makeText(app.currentId(), box.getText());
}

void TextForm::reset()
{
    box.clear();
}