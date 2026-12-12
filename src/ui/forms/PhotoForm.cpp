#include "ui/forms/PhotoForm.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ImagePickerScreen.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "services/GrayscaleFilter.h"
#include "services/BrightnessFilter.h"
#include "services/ContrastFilter.h"
#include "services/BlurFilter.h"
#include "models/PostFactory.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include <utility>

PhotoForm::PhotoForm(AppContext& context, ScreenManager& navigator)
    : PostForm(context, navigator), chooseButton("Choose picture", ButtonOutline), removeButton("Remove", ButtonOutline),
    cropX(0.0f), cropY(0.0f), zoom(1.0f), dirty(false), dragging(false),
    dragStart(Vector2{ 0.0f, 0.0f }), dragX(0.0f), dragY(0.0f), previewRect(Rectangle{ 0, 0, 0, 0 })
{
    filters[0] = &(new GrayscaleFilter())->withStrength(0.0f);
    filters[1] = &(new BrightnessFilter())->withStrength(0.0f);
    filters[2] = &(new ContrastFilter())->withStrength(0.0f);
    filters[3] = &(new BlurFilter())->withStrength(0.0f);

    zoomSlider.setRange(1.0f, 4.0f);
    zoomSlider.setValue(1.0f);
    for (int i = 0; i < 4; i++)
    {
        filterSliders[i].setRange(filters[i]->minStrength(), filters[i]->maxStrength());
        filterSliders[i].setValue(0.0f);
    }
    captionBox.setMultiline(true);
    captionBox.setMaxLength(200);
    captionBox.setPlaceholder("Write a caption... use #tags and @names");
}

PhotoForm::~PhotoForm()
{
    for (int i = 0; i < 4; i++)
    {
        delete filters[i];
    }
}

float PhotoForm::side() const
{
    return width - 24.0f;
}

float PhotoForm::buttonsY() const
{
    return originY + side() + 12.0f;
}

float PhotoForm::zoomLabelY() const
{
    return buttonsY() + 38.0f + 14.0f;
}

float PhotoForm::filtersLabelY() const
{
    return zoomLabelY() + 54.0f;
}

float PhotoForm::filterRowY(int index) const
{
    return filtersLabelY() + 26.0f + index * 54.0f;
}

float PhotoForm::captionLabelY() const
{
    return filterRowY(4) + 4.0f;
}

float PhotoForm::cropSide() const
{
    float smaller = static_cast<float>(source.width());
    if (source.height() < source.width())
    {
        smaller = static_cast<float>(source.height());
    }
    return smaller / zoom;
}

void PhotoForm::clampCrop()
{
    float edge = cropSide();
    float mostX = source.width() - edge;
    float mostY = source.height() - edge;
    if (cropX > mostX)
    {
        cropX = mostX;
    }
    if (cropY > mostY)
    {
        cropY = mostY;
    }
    if (cropX < 0.0f)
    {
        cropX = 0.0f;
    }
    if (cropY < 0.0f)
    {
        cropY = 0.0f;
    }
}

void PhotoForm::centerCrop()
{
    float edge = cropSide();
    cropX = (source.width() - edge) / 2.0f;
    cropY = (source.height() - edge) / 2.0f;
    clampCrop();
}

void PhotoForm::setZoom(float value)
{
    float before = cropSide();
    float centerX = cropX + before / 2.0f;
    float centerY = cropY + before / 2.0f;
    zoom = value;
    float after = cropSide();
    cropX = centerX - after / 2.0f;
    cropY = centerY - after / 2.0f;
    clampCrop();
}

void PhotoForm::applyFilters(Picture& picture) const
{
    for (int i = 0; i < 4; i++)
    {
        filters[i]->applyTo(picture);
    }
}

void PhotoForm::rebuildPreview()
{
    dirty = false;
    if (!source.isLoaded())
    {
        preview.clear();
        return;
    }
    int edge = static_cast<int>(cropSide());
    if (edge < 1)
    {
        edge = 1;
    }
    Picture work = source;
    work.crop(static_cast<int>(cropX), static_cast<int>(cropY), edge);
    work.resizeMax(540);
    applyFilters(work);
    preview.set(work);
}

void PhotoForm::clearPicture()
{
    source = Picture();
    preview.clear();
    dragging = false;
    dirty = false;
}

void PhotoForm::place(float y, float newWidth)
{
    originY = y;
    width = newWidth;
    float edge = side();
    previewRect = Rectangle{ 12.0f, y, edge, edge };

    float half = (newWidth - 24.0f - 8.0f) / 2.0f;
    chooseButton.setBounds(Rectangle{ 12.0f, buttonsY(), half, 38.0f });
    removeButton.setBounds(Rectangle{ 12.0f + half + 8.0f, buttonsY(), half, 38.0f });
    removeButton.setEnabled(source.isLoaded());

    zoomSlider.setBounds(Rectangle{ 24.0f, zoomLabelY() + 22.0f, newWidth - 48.0f, 24.0f });
    zoomSlider.setEnabled(source.isLoaded());
    for (int i = 0; i < 4; i++)
    {
        filterSliders[i].setBounds(Rectangle{ 24.0f, filterRowY(i) + 22.0f, newWidth - 48.0f, 24.0f });
        filterSliders[i].setEnabled(source.isLoaded());
    }
    captionBox.setBounds(Rectangle{ 12.0f, captionLabelY() + 22.0f, newWidth - 24.0f, 110.0f });
}

float PhotoForm::getHeight() const
{
    return captionLabelY() + 22.0f + 110.0f + 34.0f - originY;
}

void PhotoForm::handleDrag()
{
    Vector2 mouse = Viewport::mouse();
    if (Viewport::over(previewRect))
    {
        Widget::requestCursor(MOUSE_CURSOR_RESIZE_ALL);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            dragging = true;
            dragStart = mouse;
            dragX = cropX;
            dragY = cropY;
        }
    }
    if (!dragging)
    {
        return;
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        float scale = cropSide() / previewRect.width;
        cropX = dragX - (mouse.x - dragStart.x) * scale;
        cropY = dragY - (mouse.y - dragStart.y) * scale;
        clampCrop();
        dirty = true;
    }
    else
    {
        dragging = false;
    }
}

void PhotoForm::update()
{
    chooseButton.update();
    removeButton.update();
    captionBox.update();
    if (chooseButton.wasClicked())
    {
        nav.push(new ImagePickerScreen(app, this));
    }
    if (removeButton.wasClicked())
    {
        clearPicture();
    }
    if (!source.isLoaded())
    {
        return;
    }

    zoomSlider.update();
    if (zoomSlider.wasChanged())
    {
        setZoom(zoomSlider.getValue());
        dirty = true;
    }
    for (int i = 0; i < 4; i++)
    {
        filterSliders[i].update();
        if (filterSliders[i].wasChanged())
        {
            filters[i]->withStrength(filterSliders[i].getValue());
            dirty = true;
        }
    }
    handleDrag();
    if (dirty)
    {
        rebuildPreview();
    }
}

void PhotoForm::draw() const
{
    Theme& theme = Theme::get();
    if (source.isLoaded() && preview.isReady())
    {
        preview.draw(previewRect);
        Painter::text("Drag to move the crop", previewRect.x + 10.0f, previewRect.y + previewRect.height - 24.0f, 13.0f, Fade(WHITE, 0.85f));
    }
    else
    {
        Painter::roundOutline(previewRect, 12.0f, theme.border, theme.surface, 1.5f);
        Painter::textCentered("Drag a picture onto the window", Rectangle{ previewRect.x, previewRect.y + previewRect.height / 2.0f - 26.0f, previewRect.width, 24.0f }, 17.0f, theme.text);
        Painter::textCentered("or choose one from the app folder", Rectangle{ previewRect.x, previewRect.y + previewRect.height / 2.0f + 4.0f, previewRect.width, 20.0f }, 14.0f, theme.subtext);
    }
    chooseButton.draw();
    removeButton.draw();

    drawLabel("Zoom", zoomLabelY());
    zoomSlider.draw();
    drawLabel("Filters (they stack)", filtersLabelY());
    for (int i = 0; i < 4; i++)
    {
        std::string text = filters[i]->name() + "  " + std::to_string(static_cast<int>(filters[i]->getStrength()));
        drawLabel(text, filterRowY(i));
        filterSliders[i].draw();
    }
    drawLabel("Caption", captionLabelY());
    captionBox.draw();
    drawCounter(captionBox.getText().length(), 200, captionLabelY() + 22.0f + 110.0f + 8.0f);
}

void PhotoForm::onFileChosen(const std::string& path)
{
    Picture loaded(path);
    if (!loaded.isLoaded())
    {
        nav.say("Could not open that picture");
        return;
    }
    loaded.resizeMax(1080);
    source = std::move(loaded);
    zoom = 1.0f;
    zoomSlider.setValue(1.0f);
    centerCrop();
    dragging = false;
    rebuildPreview();
}

bool PhotoForm::wantsPicture() const
{
    return true;
}

Post* PhotoForm::build()
{
    if (!source.isLoaded())
    {
        throw ValidationException("Choose a picture first");
    }
    int edge = static_cast<int>(cropSide());
    if (edge < 1)
    {
        edge = 1;
    }
    Picture work = source;
    work.crop(static_cast<int>(cropX), static_cast<int>(cropY), edge);
    work.resizeMax(1080);
    applyFilters(work);

    std::string name = app.images.savePicture(work, "posts");
    try
    {
        return PostFactory::makePhoto(app.currentId(), captionBox.getText(), name);
    }
    catch (...)
    {
        app.images.removeFile(name);
        throw;
    }
}

void PhotoForm::reset()
{
    clearPicture();
    captionBox.clear();
    zoom = 1.0f;
    zoomSlider.setValue(1.0f);
    for (int i = 0; i < 4; i++)
    {
        filters[i]->withStrength(0.0f);
        filterSliders[i].setValue(0.0f);
    }
}