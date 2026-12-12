#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "services/DemoAccounts.h"

class LoginScreen : public Screen
{
private:
    TextBox usernameBox;
    TextBox passwordBox;
    Button loginButton;
    Button signUpButton;
    Button demoButtons[DemoAccounts::count];
    bool hasDemo;

    void attemptLogin(const std::string& username, const std::string& password);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit LoginScreen(AppContext& context);

    bool usesTopBar() const override;
    void onShow() override;
};
