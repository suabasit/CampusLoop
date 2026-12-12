#pragma once
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"

class NoticeForm : public PostForm
{
private:
    TextBox titleBox;
    TextBox bodyBox;

public:
    NoticeForm(AppContext& context, ScreenManager& navigator);

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
};