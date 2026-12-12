#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "services/Picture.h"
#include "services/FileDialog.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

EditProfileScreen::EditProfileScreen(AppContext& context)
    : Screen(context, "Edit profile"), saveButton("Save", ButtonFilled), pendingAvatar(""), saved(false)
{
    nameBox.setPlaceholder("Display name");
    nameBox.setMaxLength(30);
    bioBox.setPlaceholder("Bio");
    bioBox.setMaxLength(150);
    photoButton.setLabel("Change photo");
    photoButton.setStyle(ButtonPlain);
    photoButton.setTint(Theme::get().accent);
    photoButton.setTooltip("Pick a picture, or drop one onto the window");

    Account* user = app.currentUser();
    if (user != nullptr)
    {
        nameBox.setText(user->getDisplayName());
        bioBox.setText(user->getBio());
        privateToggle.setOn(user->isPrivate());
    }
}

EditProfileScreen::~EditProfileScreen()
{
    if (!pendingAvatar.empty() && !saved)
    {
        app.images.removeFile(pendingAvatar);
    }
}

void EditProfileScreen::onResize()
{
    float x = 16.0f;
    float width = area.width - 32.0f;
    float y = area.y;
    nameBox.setBounds(Rectangle{ x, y + 172.0f, width, 44.0f });
    bioBox.setBounds(Rectangle{ x, y + 252.0f, width, 44.0f });
    privateToggle.setBounds(Rectangle{ area.width - 16.0f - 52.0f, y + 322.0f, 52.0f, 30.0f });
    saveButton.setBounds(Rectangle{ x, y + 384.0f, width, 48.0f });
    photoButton.setBounds(Rectangle{ area.width / 2.0f - 80.0f, y + 118.0f, 160.0f, 28.0f });
}

void EditProfileScreen::handleDrop()
{
    if (!IsFileDropped())
    {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (files.count > 0)
    {
        useAvatarFile(files.paths[0]);
    }
    UnloadDroppedFiles(files);
}

void EditProfileScreen::useAvatarFile(const std::string& path)
{
    try
    {
        Picture picture(path);
        if (!picture.isLoaded())
        {
            throw FileException("Could not open that picture");
        }
        picture.cropSquare();
        picture.resizeMax(128);
        std::string name = app.images.savePicture(picture, "avatars");
        if (!pendingAvatar.empty())
        {
            app.images.removeFile(pendingAvatar);
        }
        pendingAvatar = name;
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void EditProfileScreen::save()
{
    Account* user = app.currentUser();
    if (user == nullptr)
    {
        return;
    }
    try
    {
        std::string oldAvatar = user->getAvatarName();
        user->setDisplayName(nameBox.getText());
        user->setBio(bioBox.getText());
        user->setPrivate(privateToggle.isOn());
        if (!pendingAvatar.empty())
        {
            user->setAvatarName(pendingAvatar);
            if (!oldAvatar.empty())
            {
                app.images.removeFile(oldAvatar);
            }
            saved = true;
        }
        app.users.markChanged();
        navigator().say("Profile saved");
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void EditProfileScreen::updateContent()
{
    handleDrop();
    photoButton.update();
    if (photoButton.wasClicked())
    {
        if (FileDialog::isAvailable())
        {
            FileDialog::open();
        }
        else
        {
            navigator().say("Drop a picture onto the window to change it");
        }
    }
    std::string path;
    if (FileDialog::takePicked(path))
    {
        useAvatarFile(path);
        return;
    }
    nameBox.update();
    bioBox.update();
    privateToggle.update();
    saveButton.update();
    if (saveButton.wasClicked())
    {
        save();
    }
}

void EditProfileScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Account* user = app.currentUser();
    if (user == nullptr)
    {
        return;
    }
    std::string file = user->getAvatarName();
    if (!pendingAvatar.empty())
    {
        file = pendingAvatar;
    }
    Avatar face(app.images);
    face.setBounds(Rectangle{ area.width / 2.0f - 48.0f, area.y + 20.0f, 96.0f, 96.0f });
    face.setSource(file, user->getDisplayName());
    face.setMaskColor(theme.background);
    face.draw();
    photoButton.draw();

    Painter::text("Display name", 16.0f, area.y + 150.0f, 14.0f, theme.subtext);
    nameBox.draw();
    Painter::text("Bio", 16.0f, area.y + 230.0f, 14.0f, theme.subtext);
    bioBox.draw();

    Painter::text("Private account", 16.0f, area.y + 320.0f, 17.0f, theme.text);
    Painter::text("Only approved followers see your posts", 16.0f, area.y + 342.0f, 13.0f, theme.subtext);
    privateToggle.draw();
    saveButton.draw();
}