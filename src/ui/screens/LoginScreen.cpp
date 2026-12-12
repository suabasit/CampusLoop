#include "ui/screens/LoginScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainWindow.h"
#include "ui/screens/SignUpScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

LoginScreen::LoginScreen(AppContext& context)
    : Screen(context, "Log in"), loginButton("Log in", ButtonFilled), signUpButton("Create an account", ButtonOutline), hasDemo(false)
{
    for (int i = 0; i < DemoAccounts::count; i++)
    {
        demoButtons[i].setLabel(DemoAccounts::at(i).role);
        demoButtons[i].setStyle(ButtonOutline);
        demoButtons[i].setTooltip("Log in as @" + DemoAccounts::at(i).username);
    }
    usernameBox.setPlaceholder("Username");
    usernameBox.setMaxLength(20);
    passwordBox.setPlaceholder("Password");
    passwordBox.setPassword(true);
    passwordBox.setMaxLength(40);
}

bool LoginScreen::usesTopBar() const
{
    return false;
}

void LoginScreen::onShow()
{
    usernameBox.clear();
    passwordBox.clear();
    usernameBox.focus();

    hasDemo = true;
    for (int i = 0; i < DemoAccounts::count; i++)
    {
        if (app.users.findByUsername(DemoAccounts::at(i).username) == nullptr)
        {
            hasDemo = false;
        }
    }
}

void LoginScreen::onResize()
{
    float x = 32.0f;
    float width = area.width - 64.0f;
    float top = area.height * 0.36f;
    usernameBox.setBounds(Rectangle{ x, top, width, 48.0f });
    passwordBox.setBounds(Rectangle{ x, top + 60.0f, width, 48.0f });
    loginButton.setBounds(Rectangle{ x, top + 128.0f, width, 48.0f });
    signUpButton.setBounds(Rectangle{ x, top + 214.0f, width, 48.0f });
    float slot = (width - 8.0f * (DemoAccounts::count - 1)) / DemoAccounts::count;
    for (int i = 0; i < DemoAccounts::count; i++)
    {
        demoButtons[i].setBounds(Rectangle{ x + i * (slot + 8.0f), top + 322.0f, slot, 42.0f });
    }
}

void LoginScreen::attemptLogin(const std::string& username, const std::string& password)
{
    if (TextParser::isBlank(username) || password.empty())
    {
        navigator().say("Enter your username and password");
        return;
    }
    try
    {
        Account* account = app.actions.login(username, password);
        app.session.signIn(account->getId());
        navigator().replaceAll(new MainWindow(app));
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
        passwordBox.clear();
    }
}

void LoginScreen::updateContent()
{
    usernameBox.update();
    passwordBox.update();
    loginButton.update();
    signUpButton.update();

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
        attemptLogin(usernameBox.getText(), passwordBox.getText());
        return;
    }
    for (int i = 0; i < DemoAccounts::count && hasDemo; i++)
    {
        demoButtons[i].update();
        if (demoButtons[i].wasClicked())
        {
            attemptLogin(DemoAccounts::at(i).username, DemoAccounts::at(i).password);
            return;
        }
    }
    if (signUpButton.wasClicked())
    {
        TextBox::clearFocus();
        navigator().push(new SignUpScreen(app));
    }
}

void LoginScreen::drawContent() const
{
    Theme& theme = Theme::get();
    float middle = area.width / 2.0f;
    Painter::appMark(Vector2{ middle, area.height * 0.17f }, 72.0f, theme.accent);

    Rectangle nameBox = Rectangle{ 0.0f, area.height * 0.17f + 48.0f, area.width, 34.0f };
    Painter::textCentered("CampusLoop", nameBox, 32.0f, theme.text);
    Rectangle tagBox = Rectangle{ 0.0f, nameBox.y + 36.0f, area.width, 22.0f };
    Painter::textCentered("Campus life, shared", tagBox, 16.0f, theme.subtext);

    usernameBox.draw();
    passwordBox.draw();
    loginButton.draw();

    float lineY = area.height * 0.36f + 190.0f;
    DrawRectangle(32, static_cast<int>(lineY), static_cast<int>(area.width / 2.0f - 52.0f), 1, theme.border);
    DrawRectangle(static_cast<int>(area.width / 2.0f + 20.0f), static_cast<int>(lineY), static_cast<int>(area.width / 2.0f - 52.0f), 1, theme.border);
    Rectangle orBox = Rectangle{ 0.0f, lineY - 10.0f, area.width, 20.0f };
    Painter::textCentered("or", orBox, 15.0f, theme.subtext);
    signUpButton.draw();

    if (hasDemo)
    {
        Rectangle demoBox = Rectangle{ 0.0f, area.height * 0.36f + 290.0f, area.width, 20.0f };
        Painter::textCentered("Just looking? Try a demo account", demoBox, 14.0f, theme.subtext);
        for (int i = 0; i < DemoAccounts::count; i++)
        {
            demoButtons[i].draw();
        }
    }
}
