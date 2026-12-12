#include "ui/forms/LostFoundForm.h"
#include "models/PostFactory.h"

LostFoundForm::LostFoundForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator), lostButton("I lost something", ButtonFilled), foundButton("I found something", ButtonOutline), found(false)
{
    itemBox.setMaxLength(60);
    itemBox.setPlaceholder("What is the item?");
    placeBox.setMaxLength(60);
    placeBox.setPlaceholder("Where?");
    descBox.setMultiline(true);
    descBox.setMaxLength(200);
    descBox.setPlaceholder("Describe it");
}

void LostFoundForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    float half = (newWidth - 24.0f - 8.0f) / 2.0f;
    lostButton.setBounds(Rectangle{ 12.0f, y + 22.0f, half, 40.0f });
    foundButton.setBounds(Rectangle{ 12.0f + half + 8.0f, y + 22.0f, half, 40.0f });
    itemBox.setBounds(Rectangle{ 12.0f, y + 98.0f, newWidth - 24.0f, 44.0f });
    placeBox.setBounds(Rectangle{ 12.0f, y + 174.0f, newWidth - 24.0f, 44.0f });
    descBox.setBounds(Rectangle{ 12.0f, y + 250.0f, newWidth - 24.0f, 110.0f });
}

float LostFoundForm::getHeight() const
{
    return 250.0f + 110.0f + 34.0f;
}

void LostFoundForm::update()
{
    lostButton.update();
    foundButton.update();
    itemBox.update();
    placeBox.update();
    descBox.update();
    if (lostButton.wasClicked())
    {
        found = false;
    }
    if (foundButton.wasClicked())
    {
        found = true;
    }
    if (found)
    {
        lostButton.setStyle(ButtonOutline);
        foundButton.setStyle(ButtonFilled);
    }
    else
    {
        lostButton.setStyle(ButtonFilled);
        foundButton.setStyle(ButtonOutline);
    }
}

void LostFoundForm::draw() const
{
    drawLabel("Kind", originY);
    lostButton.draw();
    foundButton.draw();
    drawLabel("Item", originY + 76.0f);
    itemBox.draw();
    drawLabel("Place", originY + 152.0f);
    placeBox.draw();
    drawLabel("Description", originY + 228.0f);
    descBox.draw();
    drawCounter(descBox.getText().length(), 200, originY + 250.0f + 110.0f + 8.0f);
}

Post* LostFoundForm::build()
{
    return PostFactory::makeLostFound(app.currentId(), found, itemBox.getText(), placeBox.getText(), descBox.getText());
}

void LostFoundForm::reset()
{
    itemBox.clear();
    placeBox.clear();
    descBox.clear();
    found = false;
}