#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextBox.h"
#include "ui/PictureReceiver.h"
#include "ui/PictureView.h"
#include "services/Picture.h"

class NewStoryScreen : public Screen, public PictureReceiver
{
private:
    Picture picture;
    PictureView preview;
    bool hasPicture;
    Button pickButton;
    Button shareButton;
    TextBox captionBox;

    NewStoryScreen(const NewStoryScreen& other) = delete;
    NewStoryScreen& operator=(const NewStoryScreen& other) = delete;

    void handleDrops();
    void shareNow();
    Rectangle previewArea() const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit NewStoryScreen(AppContext& context);

    void onFileChosen(const std::string& path) override;
};
