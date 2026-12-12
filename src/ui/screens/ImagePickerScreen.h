#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/PictureReceiver.h"
#include "ui/widgets/Button.h"

class ImagePickerScreen : public Screen
{
private:
    PictureReceiver* target;
    ScrollView scroll;
    List<std::string> names;
    Button browseButton;

    ImagePickerScreen(const ImagePickerScreen& other) = delete;
    ImagePickerScreen& operator=(const ImagePickerScreen& other) = delete;

    float tileSize() const;
    float gridTop() const;
    void browseComputer();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    ImagePickerScreen(AppContext& context, PictureReceiver* receiver);

    void onShow() override;
};