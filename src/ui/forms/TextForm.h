#pragma once
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"

class TextForm : public PostForm
{
private:
    TextBox box;

public:
    TextForm(AppContext& context, ScreenManager& navigator);

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
};