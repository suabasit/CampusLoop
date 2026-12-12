#include "ui/forms/CarouselForm.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ImagePickerScreen.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/PostFactory.h"
#include "models/CarouselPost.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

CarouselForm::CarouselForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator), addButton("Add picture", ButtonOutline)
{
    captionBox.setMultiline(true);
    captionBox.setMaxLength(200);
    captionBox.setPlaceholder("Write a caption... use #tags and @names");
}

CarouselForm::~CarouselForm()
{
    clearPictures();
}

void CarouselForm::clearPictures()
{
    for (int i = 0; i < pictures.count(); i++)
    {
        delete pictures[i];
    }
    for (int i = 0; i < views.count(); i++)
    {
        delete views[i];
    }
    pictures.clear();
    views.clear();
}

float CarouselForm::thumbSize() const
{
    return (width - 24.0f - 4.0f * 8.0f) / 5.0f;
}

Rectangle CarouselForm::thumbRect(int index) const
{
    float size = thumbSize();
    return Rectangle{ 12.0f + index * (size + 8.0f), originY + 24.0f, size, size };
}

void CarouselForm::removePicture(int index)
{
    delete pictures[index];
    delete views[index];
    pictures.removeAt(index);
    views.removeAt(index);
}

void CarouselForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    float size = thumbSize();
    addButton.setBounds(Rectangle{ 12.0f, y + 24.0f + size + 12.0f, newWidth - 24.0f, 40.0f });
    addButton.setEnabled(pictures.count() < CarouselPost::getMaxImages());
    captionBox.setBounds(Rectangle{ 12.0f, y + 24.0f + size + 12.0f + 40.0f + 36.0f, newWidth - 24.0f, 110.0f });
}

float CarouselForm::getHeight() const
{
    return 24.0f + thumbSize() + 12.0f + 40.0f + 36.0f + 110.0f + 34.0f;
}

void CarouselForm::update()
{
    addButton.update();
    captionBox.update();
    if (addButton.wasClicked())
    {
        nav.push(new ImagePickerScreen(app, this));
    }
    for (int i = 0; i < pictures.count(); i++)
    {
        if (Viewport::over(thumbRect(i)))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                removePicture(i);
                return;
            }
        }
    }
}

void CarouselForm::draw() const
{
    Theme& theme = Theme::get();
    drawLabel("Pictures (" + std::to_string(pictures.count()) + "/5) - tap one to remove it", originY);
    for (int i = 0; i < 5; i++)
    {
        Rectangle box = thumbRect(i);
        if (i < views.count())
        {
            views[i]->draw(box);
            Vector2 corner = Vector2{ box.x + box.width - 10.0f, box.y + 10.0f };
            DrawCircleV(corner, 9.0f, Fade(BLACK, 0.6f));
            Painter::icon("close", Rectangle{ corner.x - 6.0f, corner.y - 6.0f, 12.0f, 12.0f }, WHITE);
        }
        else
        {
            Painter::roundOutline(box, 8.0f, theme.border, theme.surface, 1.5f);
        }
    }
    addButton.draw();
    drawLabel("Caption", originY + 24.0f + thumbSize() + 12.0f + 40.0f + 12.0f);
    captionBox.draw();
    drawCounter(captionBox.getText().length(), 200, originY + 24.0f + thumbSize() + 12.0f + 40.0f + 36.0f + 110.0f + 8.0f);
}

void CarouselForm::onFileChosen(const std::string& path)
{
    if (pictures.count() >= CarouselPost::getMaxImages())
    {
        nav.say("A carousel holds at most 5 pictures");
        return;
    }
    Picture* picture = new Picture(path);
    if (!picture->isLoaded())
    {
        delete picture;
        nav.say("Could not open that picture");
        return;
    }
    picture->cropSquare();
    picture->resizeMax(1080);
    PictureView* view = new PictureView();
    view->set(*picture);
    pictures.add(picture);
    views.add(view);
}

bool CarouselForm::wantsPicture() const
{
    return true;
}

Post* CarouselForm::build()
{
    if (pictures.isEmpty())
    {
        throw ValidationException("Add at least one picture");
    }
    List<std::string> names;
    try
    {
        for (int i = 0; i < pictures.count(); i++)
        {
            names.add(app.images.savePicture(*pictures[i], "posts"));
        }
        return PostFactory::makeCarousel(app.currentId(), captionBox.getText(), names);
    }
    catch (...)
    {
        for (int i = 0; i < names.count(); i++)
        {
            app.images.removeFile(names[i]);
        }
        throw;
    }
}

void CarouselForm::reset()
{
    clearPictures();
    captionBox.clear();
}