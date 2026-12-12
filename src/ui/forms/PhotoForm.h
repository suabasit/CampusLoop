#pragma once
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Slider.h"
#include "ui/PictureView.h"
#include "services/Picture.h"
#include "services/Filter.h"

class PhotoForm : public PostForm
{
private:
    Picture source;
    PictureView preview;
    Button chooseButton;
    Button removeButton;
    Slider zoomSlider;
    Slider filterSliders[4];
    Filter* filters[4];
    TextBox captionBox;
    float cropX;
    float cropY;
    float zoom;
    bool dirty;
    bool dragging;
    Vector2 dragStart;
    float dragX;
    float dragY;
    Rectangle previewRect;

    float side() const;
    float buttonsY() const;
    float zoomLabelY() const;
    float filtersLabelY() const;
    float filterRowY(int index) const;
    float captionLabelY() const;
    float cropSide() const;

    void clampCrop();
    void centerCrop();
    void setZoom(float value);
    void applyFilters(Picture& picture) const;
    void rebuildPreview();
    void clearPicture();
    void handleDrag();

public:
    PhotoForm(AppContext& context, ScreenManager& navigator);
    ~PhotoForm();

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
    void onFileChosen(const std::string& path) override;
    bool wantsPicture() const override;
};