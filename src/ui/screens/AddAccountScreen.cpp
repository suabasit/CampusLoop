#include "ui/screens/AddAccountScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainWindow.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

AddAccountScreen::AddAccountScreen(AppContext& context)
    : Screen(context, "Add account"), loginButton("Log in", ButtonFilled)
{
    usernameBox.setPlaceholder("Username");
    usernameBox.setMaxLength(20);
    passwordBox.setPlaceholder("Password");
    passwordBox.setPassword(true);
    passwordBox.setMaxLength(40);
}

void AddAccountScreen::onShow()
{
    usernameBox.focus();
}

void AddAccountScreen::onResize()
{
    float x = 32.0f;
    float width = area.width - 64.0f;
    float y = area.y + 40.0f;
    usernameBox.setBounds(Rectangle{ x, y, width, 48.0f });
    passwordBox.setBounds(Rectangle{ x, y + 60.0f, width, 48.0f });
    loginButton.setBounds(Rectangle{ x, y + 128.0f, width, 48.0f });
}

void AddAccountScreen::attempt()
{
    if (TextParser::isBlank(usernameBox.getText()) || passwordBox.getText().empty())
    {
        navigator().say("Enter the username and password");
        return;
    }
    try
    {
        Account* account = app.actions.login(usernameBox.getText(), passwordBox.getText());
        app.session.signIn(account->getId());
        navigator().replaceAll(new MainWindow(app));
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
        passwordBox.clear();
    }
}

void AddAccountScreen::updateContent()
{
    usernameBox.update();
    passwordBox.update();
    loginButton.update();
    if (IsKeyPressed(KEY_TAB))
    {
        if (usernameBox.isFocused())
        {
            passwordBox.focus();
        }
        else
        {
            usernameBox.focus();
        }
    }
    if (usernameBox.wasSubmitted())
    {
        passwordBox.focus();
    }
    if (loginButton.wasClicked() || passwordBox.wasSubmitted())
    {
        attempt();
    }
}

void AddAccountScreen::drawContent() const
{
    usernameBox.draw();
    passwordBox.draw();
    loginButton.draw();
    Painter::textCentered("You stay signed in to your other accounts", Rectangle{ 0.0f, area.y + 200.0f, area.width, 20.0f }, 14.0f, Theme::get().subtext);
}