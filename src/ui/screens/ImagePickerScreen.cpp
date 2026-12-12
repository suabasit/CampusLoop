#include "ui/screens/ImagePickerScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "services/FileDialog.h"
#include "core/Theme.h"

namespace
{
    const float browseBarHeight = 64.0f;
}

ImagePickerScreen::ImagePickerScreen(AppContext& context, PictureReceiver* receiver)
    : Screen(context, "Choose a picture"), target(receiver)
{
    browseButton.setLabel("Browse this computer...");
    browseButton.setStyle(ButtonFilled);
    browseButton.setTooltip("Open the file picker");
}

void ImagePickerScreen::onShow()
{
    names.clear();
    app.images.listIn("art", names);
}

float ImagePickerScreen::gridTop() const
{
    if (FileDialog::isAvailable())
    {
        return browseBarHeight;
    }
    return 0.0f;
}

void ImagePickerScreen::onResize()
{
    browseButton.setBounds(Rectangle{ 16.0f, area.y + 12.0f, area.width - 32.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + gridTop(), area.width, area.height - gridTop() });
}

float ImagePickerScreen::tileSize() const
{
    return (area.width - 2.0f) / 3.0f;
}

void ImagePickerScreen::browseComputer()
{
    FileDialog::open();
}

void ImagePickerScreen::updateContent()
{
    if (FileDialog::isAvailable())
    {
        browseButton.update();
        if (browseButton.wasClicked())
        {
            browseComputer();
        }
        std::string path;
        if (FileDialog::takePicked(path))
        {
            target->onFileChosen(path);
            navigator().pop();
            return;
        }
    }

    float size = tileSize();
    int rows = (names.count() + 2) / 3;
    scroll.setContentHeight(rows * (size + 1.0f) + 16.0f);
    scroll.update();

    int chosen = -1;
    scroll.beginInput();
    float top = scroll.getBounds().y - scroll.scrollY();
    for (int i = 0; i < names.count(); i++)
    {
        float x = (i % 3) * (size + 1.0f);
        float y = top + (i / 3) * (size + 1.0f);
        if (Viewport::over(Rectangle{ x, y, size, size }))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                chosen = i;
            }
        }
    }
    scroll.endInput();

    if (chosen != -1)
    {
        target->onFileChosen(ImageStore::pathOf(names[chosen]));
        navigator().pop();
    }
}

void ImagePickerScreen::drawContent() const
{
    Theme& theme = Theme::get();
    if (FileDialog::isAvailable())
    {
        DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(browseBarHeight), theme.surface);
        DrawRectangle(0, static_cast<int>(area.y + browseBarHeight) - 1, static_cast<int>(area.width), 1, theme.border);
        browseButton.draw();
    }
    if (names.isEmpty())
    {
        float y = area.y + gridTop() + 60.0f;
        Painter::textCentered("No sample pictures found", Rectangle{ 0.0f, y, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Browse your computer or drop a picture onto the window", Rectangle{ 0.0f, y + 30.0f, area.width, 20.0f }, 14.0f, theme.subtext);
        return;
    }
    float size = tileSize();
    float top = scroll.getBounds().y - scroll.scrollY();
    scroll.beginClip();
    for (int i = 0; i < names.count(); i++)
    {
        float x = (i % 3) * (size + 1.0f);
        float y = top + (i / 3) * (size + 1.0f);
        Rectangle box = Rectangle{ x, y, size, size };
        Texture2D texture = Texture2D{};
        if (app.images.getTexture(names[i], texture))
        {
            float edge = static_cast<float>(texture.width);
            if (texture.height < texture.width)
            {
                edge = static_cast<float>(texture.height);
            }
            Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
            DrawTexturePro(texture, source, box, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawRectangleRec(box, theme.border);
        }
    }
    scroll.endClip();
    scroll.draw();
}
