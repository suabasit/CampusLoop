#include "ui/screens/NewStoryScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ImagePickerScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

NewStoryScreen::NewStoryScreen(AppContext& context)
    : Screen(context, "New story"), hasPicture(false)
{
    pickButton.setLabel("Choose picture");
    pickButton.setStyle(ButtonOutline);
    shareButton.setLabel("Share story");
    shareButton.setStyle(ButtonFilled);
    captionBox.setPlaceholder("Add a caption (optional)");
    captionBox.setMaxLength(100);
}

void NewStoryScreen::onResize()
{
    float half = (area.width - 44.0f) / 2.0f;
    pickButton.setBounds(Rectangle{ 16.0f, area.y + 14.0f, half, 40.0f });
    shareButton.setBounds(Rectangle{ 28.0f + half, area.y + 14.0f, half, 40.0f });
    captionBox.setBounds(Rectangle{ 16.0f, area.y + 66.0f, area.width - 32.0f, 40.0f });
}

Rectangle NewStoryScreen::previewArea() const
{
    return Rectangle{ 16.0f, area.y + 120.0f, area.width - 32.0f, area.height - 136.0f };
}

void NewStoryScreen::onFileChosen(const std::string& path)
{
    Picture loaded(path);
    if (!loaded.isLoaded())
    {
        navigator().say("Could not open that picture");
        return;
    }
    loaded.resizeMax(1080);
    picture = loaded;
    preview.set(picture);
    hasPicture = preview.isReady();
}

void NewStoryScreen::handleDrops()
{
    if (!IsFileDropped())
    {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (files.count > 0)
    {
        onFileChosen(files.paths[0]);
    }
    UnloadDroppedFiles(files);
}

void NewStoryScreen::shareNow()
{
    if (!hasPicture)
    {
        navigator().say("Pick a picture first");
        return;
    }
    std::string name = "";
    try
    {
        name = app.images.savePicture(picture, "stories");
        app.actions.postStory(app.currentId(), name, captionBox.getText());
        navigator().say("Added to your story");
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        if (!name.empty())
        {
            app.images.removeFile(name);
        }
        navigator().say(problem.what());
    }
}

void NewStoryScreen::updateContent()
{
    handleDrops();
    pickButton.update();
    if (pickButton.wasClicked())
    {
        navigator().push(new ImagePickerScreen(app, this));
        return;
    }
    captionBox.update();
    shareButton.update();
    if (shareButton.wasClicked())
    {
        shareNow();
    }
}

void NewStoryScreen::drawContent() const
{
    Theme& theme = Theme::get();
    pickButton.draw();
    shareButton.draw();
    captionBox.draw();

    Rectangle frame = previewArea();
    if (!hasPicture)
    {
        Painter::roundOutline(frame, 14.0f, theme.border, theme.surface, 1.5f);
        Painter::icon("story", Rectangle{ frame.x + frame.width / 2.0f - 24.0f, frame.y + frame.height / 2.0f - 60.0f, 48.0f, 48.0f }, theme.subtext);
        Painter::textCentered("Choose a picture or drop one on the window", Rectangle{ frame.x, frame.y + frame.height / 2.0f, frame.width, 22.0f }, 15.0f, theme.subtext);
        Painter::textCentered("Stories disappear after 24 hours", Rectangle{ frame.x, frame.y + frame.height / 2.0f + 26.0f, frame.width, 20.0f }, 13.0f, theme.subtext);
        return;
    }
    DrawRectangleRec(frame, Color{ 12, 12, 14, 255 });
    float scale = frame.width / picture.width();
    if (picture.height() * scale > frame.height)
    {
        scale = frame.height / picture.height();
    }
    float shownWidth = picture.width() * scale;
    float shownHeight = picture.height() * scale;
    preview.draw(Rectangle{ frame.x + (frame.width - shownWidth) / 2.0f, frame.y + (frame.height - shownHeight) / 2.0f, shownWidth, shownHeight });
    if (!captionBox.getText().empty())
    {
        Rectangle band = Rectangle{ frame.x, frame.y + frame.height - 48.0f, frame.width, 48.0f };
        DrawRectangleRec(band, Fade(BLACK, 0.55f));
        Painter::textCentered(Painter::fitted(captionBox.getText(), 15.0f, frame.width - 24.0f), band, 15.0f, WHITE);
    }
}
