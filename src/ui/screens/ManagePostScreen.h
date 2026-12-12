#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class ManagePostScreen : public Screen
{
private:
    int postId;
    TextBox captionBox;
    Button saveButton;
    Button deleteButton;
    Button reportButton;
    bool canEdit;
    bool canRemove;
    bool canReport;

    ManagePostScreen(const ManagePostScreen& other) = delete;
    ManagePostScreen& operator=(const ManagePostScreen& other) = delete;

    void saveNow();
    void deleteNow();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    ManagePostScreen(AppContext& context, int id);

    void onShow() override;
};