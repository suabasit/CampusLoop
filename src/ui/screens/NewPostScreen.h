#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextBox.h"
#include "ui/forms/PostForm.h"

class NewPostScreen : public Screen
{
private:
    static constexpr int kindCount = 7;
    static constexpr float headerHeight = 232.0f;

    ScrollView scroll;
    Button kindButtons[kindCount];
    Button shareButton;
    Button draftButton;
    TextBox dateBox;
    TextBox timeBox;
    Button scheduleButton;
    Button capsuleButton;
    PostForm* form;
    int kindIndex;

    NewPostScreen(const NewPostScreen& other) = delete;
    NewPostScreen& operator=(const NewPostScreen& other) = delete;

    bool kindAllowed(int index) const;
    PostForm* makeForm(int index);
    void chooseKind(int index);
    void publishNow();
    void draftNow();
    void laterNow(bool asCapsule);
    void handleDrops();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit NewPostScreen(AppContext& context);
    ~NewPostScreen();

    void onShow() override;
    bool usesTopBar() const override;
};