#include "ui/forms/PollForm.h"
#include "models/PostFactory.h"
#include "core/List.h"

PollForm::PollForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator), addButton("Add option", ButtonOutline), removeButton("Remove last", ButtonOutline), optionCount(2)
{
    questionBox.setMaxLength(120);
    questionBox.setPlaceholder("Ask a question");
    for (int i = 0; i < 4; i++)
    {
        optionBoxes[i].setMaxLength(40);
        optionBoxes[i].setPlaceholder("Option " + std::to_string(i + 1));
    }
}

void PollForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    questionBox.setBounds(Rectangle{ 12.0f, y + 24.0f, newWidth - 24.0f, 44.0f });
    for (int i = 0; i < 4; i++)
    {
        optionBoxes[i].setBounds(Rectangle{ 12.0f, y + 108.0f + i * 52.0f, newWidth - 24.0f, 44.0f });
        optionBoxes[i].setVisible(i < optionCount);
    }
    float buttonsY = y + 108.0f + optionCount * 52.0f + 4.0f;
    float half = (newWidth - 24.0f - 8.0f) / 2.0f;
    addButton.setBounds(Rectangle{ 12.0f, buttonsY, half, 40.0f });
    removeButton.setBounds(Rectangle{ 12.0f + half + 8.0f, buttonsY, half, 40.0f });
    addButton.setEnabled(optionCount < 4);
    removeButton.setEnabled(optionCount > 2);
}

float PollForm::getHeight() const
{
    return 108.0f + optionCount * 52.0f + 4.0f + 40.0f + 20.0f;
}

void PollForm::update()
{
    questionBox.update();
    for (int i = 0; i < optionCount; i++)
    {
        optionBoxes[i].update();
    }
    addButton.update();
    removeButton.update();
    if (addButton.wasClicked() && optionCount < 4)
    {
        optionCount++;
    }
    if (removeButton.wasClicked() && optionCount > 2)
    {
        optionCount--;
        optionBoxes[optionCount].clear();
        if (optionBoxes[optionCount].isFocused())
        {
            TextBox::clearFocus();
        }
    }
}

void PollForm::draw() const
{
    drawLabel("Question", originY);
    questionBox.draw();
    drawLabel("Options (2 to 4)", originY + 84.0f);
    for (int i = 0; i < optionCount; i++)
    {
        optionBoxes[i].draw();
    }
    addButton.draw();
    removeButton.draw();
}

Post* PollForm::build()
{
    List<std::string> options;
    for (int i = 0; i < optionCount; i++)
    {
        options.add(optionBoxes[i].getText());
    }
    return PostFactory::makePoll(app.currentId(), questionBox.getText(), options);
}

void PollForm::reset()
{
    questionBox.clear();
    for (int i = 0; i < 4; i++)
    {
        optionBoxes[i].clear();
    }
    optionCount = 2;
}