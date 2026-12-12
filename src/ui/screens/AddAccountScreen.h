#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class AddAccountScreen : public Screen
{
private:
    TextBox usernameBox;
    TextBox passwordBox;
    Button loginButton;

    void attempt();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit AddAccountScreen(AppContext& context);

    void onShow() override;
};