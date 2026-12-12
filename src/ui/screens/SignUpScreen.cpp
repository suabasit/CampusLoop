#include "ui/screens/SignUpScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainWindow.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/StudentId.h"

SignUpScreen::SignUpScreen(AppContext& context)
    : Screen(context, "Create an account"), createButton("Create account", ButtonFilled)
{
    idBox.setPlaceholder("Student ID (like cs26-1042)");
    idBox.setMaxLength(12);
    usernameBox.setPlaceholder("Username");
    usernameBox.setMaxLength(20);
    nameBox.setPlaceholder("Display name");
    nameBox.setMaxLength(30);
    passwordBox.setPlaceholder("Password (6 or more characters)");
    passwordBox.setPassword(true);
    passwordBox.setMaxLength(40);
    confirmBox.setPlaceholder("Repeat password");
    confirmBox.setPassword(true);
    confirmBox.setMaxLength(40);
}

void SignUpScreen::onShow()
{
    idBox.focus();
}

void SignUpScreen::onResize()
{
    float x = 32.0f;
    float width = area.width - 64.0f;
    float y = area.y + 28.0f;
    TextBox* boxes[5] = { &idBox, &usernameBox, &nameBox, &passwordBox, &confirmBox };
    for (int i = 0; i < 5; i++)
    {
        boxes[i]->setBounds(Rectangle{ x, y + i * 60.0f, width, 48.0f });
    }
    createButton.setBounds(Rectangle{ x, y + 5 * 60.0f + 16.0f, width, 48.0f });
}

void SignUpScreen::focusNext()
{
    if (idBox.isFocused())
    {
        usernameBox.focus();
    }
    else if (usernameBox.isFocused())
    {
        nameBox.focus();
    }
    else if (nameBox.isFocused())
    {
        passwordBox.focus();
    }
    else if (passwordBox.isFocused())
    {
        confirmBox.focus();
    }
    else
    {
        idBox.focus();
    }
}

void SignUpScreen::attemptSignUp()
{
    if (passwordBox.getText() != confirmBox.getText())
    {
        navigator().say("The two passwords do not match");
        return;
    }
    try
    {
        StudentId studentId(idBox.getText());
        app.actions.signUpStudent(usernameBox.getText(), nameBox.getText(), passwordBox.getText(), studentId);
        Account* account = app.actions.login(usernameBox.getText(), passwordBox.getText());
        app.session.signIn(account->getId());
        navigator().replaceAll(new MainWindow(app));
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void SignUpScreen::updateContent()
{
    idBox.update();
    usernameBox.update();
    nameBox.update();
    passwordBox.update();
    confirmBox.update();
    createButton.update();

    if (IsKeyPressed(KEY_TAB))
    {
        focusNext();
    }
    if (idBox.wasSubmitted() || usernameBox.wasSubmitted() || nameBox.wasSubmitted() || passwordBox.wasSubmitted())
    {
        focusNext();
    }
    if (createButton.wasClicked() || confirmBox.wasSubmitted())
    {
        attemptSignUp();
    }
}

void SignUpScreen::drawContent() const
{
    idBox.draw();
    usernameBox.draw();
    nameBox.draw();
    passwordBox.draw();
    confirmBox.draw();
    createButton.draw();

    Rectangle note = Rectangle{ 0.0f, area.y + 28.0f + 5 * 60.0f + 76.0f, area.width, 20.0f };
    Painter::textCentered("Student accounts need a student ID", note, 14.0f, Theme::get().subtext);
}