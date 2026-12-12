#pragma once
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class PollForm : public PostForm
{
private:
    TextBox questionBox;
    TextBox optionBoxes[4];
    Button addButton;
    Button removeButton;
    int optionCount;

public:
    PollForm(AppContext& context, ScreenManager& navigator);

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
};