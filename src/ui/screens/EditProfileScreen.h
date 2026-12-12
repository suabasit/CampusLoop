#pragma once
#include <string>
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Toggle.h"
#include "ui/widgets/Button.h"

class EditProfileScreen : public Screen
{
private:
    TextBox nameBox;
    TextBox bioBox;
    Toggle privateToggle;
    Button saveButton;
    Button photoButton;
    std::string pendingAvatar;
    bool saved;

    EditProfileScreen(const EditProfileScreen& other) = delete;
    EditProfileScreen& operator=(const EditProfileScreen& other) = delete;

    void handleDrop();
    void useAvatarFile(const std::string& path);
    void save();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit EditProfileScreen(AppContext& context);
    ~EditProfileScreen();
};