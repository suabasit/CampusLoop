#include "ui/screens/MainWindow.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/PlaceholderScreen.h"
#include "ui/screens/HomeScreen.h"
#include "ui/screens/ExploreScreen.h"
#include "ui/screens/NewPostScreen.h"
#include "ui/screens/NotificationScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/ChatListScreen.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "services/CalmMode.h"

namespace
{
    const char* tabIcons[5] = { "home", "search", "plus", "bell", "user" };
    const char* tabNames[5] = { "Home", "Explore", "New post", "Notifications", "Profile" };
}

MainWindow::MainWindow(AppContext& context)
    : Screen(context, "CampusLoop"), current(0), watcher(context)
{
    for (int i = 0; i < tabCount; i++)
    {
        tabs[i] = makeTab(i);
        tabButtons[i].setIcon(tabIcons[i]);
        tabButtons[i].setStyle(ButtonPlain);
        tabButtons[i].setTooltip(tabNames[i]);
    }
    messagesButton.setIcon("send");
    messagesButton.setStyle(ButtonPlain);
    messagesButton.setTooltip("Messages");
}

MainWindow::~MainWindow()
{
    for (int i = 0; i < tabCount; i++)
    {
        delete tabs[i];
    }
}

Screen* MainWindow::makeTab(int index)
{
    if (index == 0)
    {
        return new HomeScreen(app);
    }
    if (index == 1)
    {
        return new ExploreScreen(app);
    }
    if (index == 2)
    {
        return new NewPostScreen(app);
    }
    if (index == 3)
    {
        return new NotificationScreen(app);
    }
    if (index == 4)
    {
        return new ProfileScreen(app, app.currentId(), true);
    }
    return new PlaceholderScreen(app, tabNames[0], false);
}

void MainWindow::attach(ScreenManager* manager)
{
    Screen::attach(manager);
    for (int i = 0; i < tabCount; i++)
    {
        tabs[i]->attach(manager);
    }
}

bool MainWindow::usesTopBar() const
{
    return false;
}

int MainWindow::getCurrentTab() const
{
    return current;
}

void MainWindow::selectTab(int index)
{
    if (index < 0 || index >= tabCount)
    {
        return;
    }
    current = index;
    tabs[current]->onShow();
}

void MainWindow::onShow()
{
    tabs[current]->onShow();
}

void MainWindow::onResize()
{
    float width = static_cast<float>(Viewport::width());
    float height = static_cast<float>(Viewport::height());

    float slot = width / tabCount;
    for (int i = 0; i < tabCount; i++)
    {
        tabButtons[i].setBounds(Rectangle{ slot * i + (slot - 48.0f) / 2.0f, height - bottomBarHeight + 4.0f, 48.0f, 48.0f });
    }
    messagesButton.setBounds(Rectangle{ width - 52.0f, 4.0f, 44.0f, 44.0f });

    Rectangle inner = Rectangle{ 0.0f, topBarHeight, width, height - topBarHeight - bottomBarHeight };
    for (int i = 0; i < tabCount; i++)
    {
        tabs[i]->setArea(inner);
        tabs[i]->resize();
    }
}

void MainWindow::updateContent()
{
    int request = app.takeTabRequest();
    if (request >= 0)
    {
        selectTab(request);
    }

    Theme& theme = Theme::get();
    for (int i = 0; i < tabCount; i++)
    {
        if (i == current)
        {
            tabButtons[i].setTint(theme.accent);
        }
        else
        {
            tabButtons[i].setTint(theme.subtext);
        }
        tabButtons[i].update();
        if (tabButtons[i].wasClicked())
        {
            selectTab(i);
        }
    }

    messagesButton.update();
    if (messagesButton.wasClicked())
    {
        navigator().push(new ChatListScreen(app));
    }

    bool control = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    if (control && IsKeyPressed(KEY_N))
    {
        selectTab(2);
    }

    tabs[current]->update();
}

void MainWindow::drawContent() const
{
    Theme& theme = Theme::get();
    float width = static_cast<float>(Viewport::width());
    float height = static_cast<float>(Viewport::height());

    tabs[current]->draw();

    DrawRectangle(0, 0, Viewport::width(), static_cast<int>(topBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(topBarHeight) - 1, Viewport::width(), 1, theme.border);
    Painter::appMark(Vector2{ 30.0f, topBarHeight / 2.0f }, 28.0f, theme.accent);
    Painter::text("CampusLoop", 52.0f, (topBarHeight - 22.0f) / 2.0f, 22.0f, theme.text);
    messagesButton.draw();

    DrawRectangle(0, static_cast<int>(height - bottomBarHeight), static_cast<int>(width), static_cast<int>(bottomBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(height - bottomBarHeight), static_cast<int>(width), 1, theme.border);
    for (int i = 0; i < tabCount; i++)
    {
        tabButtons[i].draw();
    }

    if (CalmMode::isQuietNow(app.config))
    {
        Painter::text("Quiet hours", width - 150.0f, (topBarHeight - 14.0f) / 2.0f, 14.0f, theme.subtext);
        return;
    }
    Rectangle bell = tabButtons[3].getBounds();
    Painter::badge(Vector2{ bell.x + 33.0f, bell.y + 13.0f }, watcher.unreadNotifications(), theme.danger);
    Rectangle mail = messagesButton.getBounds();
    Painter::badge(Vector2{ mail.x + 33.0f, mail.y + 11.0f }, watcher.unreadMessages(), theme.danger);
}