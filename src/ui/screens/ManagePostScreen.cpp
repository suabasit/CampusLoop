#include "ui/screens/ManagePostScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ReportPostScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const int askDelete = 1;
}

ManagePostScreen::ManagePostScreen(AppContext& context, int id)
    : Screen(context, "Manage post"), postId(id), saveButton("Save changes", ButtonFilled),
    deleteButton("Delete post", ButtonOutline), reportButton("Report post", ButtonOutline),
    canEdit(false), canRemove(false), canReport(false)
{
    captionBox.setMultiline(true);
    captionBox.setMaxLength(500);
    captionBox.setPlaceholder("Caption");
    deleteButton.setTint(Theme::get().danger);

    Post* post = app.posts.findById(postId);
    if (post != nullptr)
    {
        canEdit = post->getAuthorId() == app.currentId();
        canRemove = app.actions.canDelete(app.currentId(), *post);
        canReport = !canEdit;
        captionBox.setText(post->getCaption());
    }
}

void ManagePostScreen::onShow()
{
    if (canEdit)
    {
        captionBox.focus();
    }
}

void ManagePostScreen::onResize()
{
    float width = area.width - 32.0f;
    captionBox.setBounds(Rectangle{ 16.0f, area.y + 40.0f, width, 200.0f });
    saveButton.setBounds(Rectangle{ 16.0f, area.y + 276.0f, width, 48.0f });
    if (canEdit)
    {
        deleteButton.setBounds(Rectangle{ 16.0f, area.y + 336.0f, width, 48.0f });
    }
    else
    {
        reportButton.setBounds(Rectangle{ 16.0f, area.y + 100.0f, width, 48.0f });
        deleteButton.setBounds(Rectangle{ 16.0f, area.y + 160.0f, width, 48.0f });
    }
}

void ManagePostScreen::saveNow()
{
    try
    {
        app.actions.editCaption(app.currentId(), postId, captionBox.getText());
        navigator().say("Post updated");
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void ManagePostScreen::deleteNow()
{
    try
    {
        app.actions.deletePost(app.currentId(), postId);
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void ManagePostScreen::updateContent()
{
    if (app.posts.findById(postId) == nullptr)
    {
        navigator().pop();
        return;
    }
    int answer = navigator().takeAnswer(askDelete);
    if (answer == 1)
    {
        deleteNow();
        return;
    }

    if (canEdit)
    {
        captionBox.update();
        saveButton.update();
        if (saveButton.wasClicked())
        {
            saveNow();
            return;
        }
    }
    if (canReport)
    {
        reportButton.update();
        if (reportButton.wasClicked())
        {
            navigator().push(new ReportPostScreen(app, postId, 2));
            return;
        }
    }
    if (canRemove)
    {
        deleteButton.update();
        if (deleteButton.wasClicked())
        {
            navigator().ask("Delete post", "You can undo this for five seconds afterwards.", askDelete, "Delete", "Cancel");
        }
    }
}

void ManagePostScreen::drawContent() const
{
    Theme& theme = Theme::get();
    if (canEdit)
    {
        Painter::text("Caption", 16.0f, area.y + 16.0f, 14.0f, theme.subtext);
        captionBox.draw();
        std::string counter = std::to_string(captionBox.getText().length()) + "/500";
        float counterWidth = Painter::width(counter, 13.0f);
        Painter::text(counter, area.width - 16.0f - counterWidth, area.y + 246.0f, 13.0f, theme.subtext);
        saveButton.draw();
    }
    else
    {
        Painter::text("You are not the author of this post.", 16.0f, area.y + 24.0f, 16.0f, theme.text);
        if (canRemove)
        {
            Painter::text("Your role lets you remove it.", 16.0f, area.y + 50.0f, 14.0f, theme.subtext);
        }
        if (canReport)
        {
            reportButton.draw();
        }
    }
    if (canRemove)
    {
        deleteButton.draw();
    }
}