#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class SignUpScreen : public Screen
{
private:
    TextBox idBox;
    TextBox usernameBox;
    TextBox nameBox;
    TextBox passwordBox;
    TextBox confirmBox;
    Button createButton;

    void attemptSignUp();
    void focusNext();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit SignUpScreen(AppContext& context);

    void onShow() override;
};