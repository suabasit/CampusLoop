#include "ui/forms/NoticeForm.h"
#include "models/PostFactory.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

NoticeForm::NoticeForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator)
{
    titleBox.setMaxLength(60);
    titleBox.setPlaceholder("Notice title");
    bodyBox.setMultiline(true);
    bodyBox.setMaxLength(500);
    bodyBox.setPlaceholder("Notice text");
}

void NoticeForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    titleBox.setBounds(Rectangle{ 12.0f, y + 24.0f, newWidth - 24.0f, 44.0f });
    bodyBox.setBounds(Rectangle{ 12.0f, y + 108.0f, newWidth - 24.0f, 180.0f });
}

float NoticeForm::getHeight() const
{
    return 108.0f + 180.0f + 60.0f;
}

void NoticeForm::update()
{
    titleBox.update();
    bodyBox.update();
}

void NoticeForm::draw() const
{
    drawLabel("Title", originY);
    titleBox.draw();
    drawLabel("Text", originY + 84.0f);
    bodyBox.draw();
    drawCounter(bodyBox.getText().length(), 500, originY + 108.0f + 180.0f + 8.0f);
    Painter::text("The notice is pinned in every feed and everyone is notified.", 12.0f, originY + 108.0f + 180.0f + 30.0f, 13.0f, Theme::get().subtext);
}

Post* NoticeForm::build()
{
    Account* me = app.currentUser();
    if (me == nullptr)
    {
        throw PermissionException("You are not signed in");
    }
    return PostFactory::makeNotice(*me, titleBox.getText(), bodyBox.getText());
}

void NoticeForm::reset()
{
    titleBox.clear();
    bodyBox.clear();
}