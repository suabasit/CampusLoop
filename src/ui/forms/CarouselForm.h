#pragma once
#include "core/List.h"
#include "ui/forms/PostForm.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/PictureView.h"
#include "services/Picture.h"

class CarouselForm : public PostForm
{
private:
    List<Picture*> pictures;
    List<PictureView*> views;
    Button addButton;
    TextBox captionBox;

    float thumbSize() const;
    Rectangle thumbRect(int index) const;
    void removePicture(int index);
    void clearPictures();

public:
    CarouselForm(AppContext& context, ScreenManager& navigator);
    ~CarouselForm();

    void place(float y, float newWidth) override;
    float getHeight() const override;
    void update() override;
    void draw() const override;
    Post* build() override;
    void reset() override;
    void onFileChosen(const std::string& path) override;
    bool wantsPicture() const override;
};