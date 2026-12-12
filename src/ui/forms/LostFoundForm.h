#pragma once
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class LostFoundForm : public PostForm
{
private:
    Button lostButton;
    Button foundButton;
    TextBox itemBox;
    TextBox placeBox;
    TextBox descBox;
    bool found;

public:
    LostFoundForm(AppContext& context, ScreenManager& navigator);

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
};