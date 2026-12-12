#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/InboxWatcher.h"

class MainWindow : public Screen
{
private:
    static constexpr int tabCount = 5;
    static constexpr float bottomBarHeight = 56.0f;

    Screen* tabs[tabCount];
    Button tabButtons[tabCount];
    Button messagesButton;
    int current;
    InboxWatcher watcher;

    MainWindow(const MainWindow& other) = delete;
    MainWindow& operator=(const MainWindow& other) = delete;

    Screen* makeTab(int index);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit MainWindow(AppContext& context);
    ~MainWindow();

    void selectTab(int index);
    int getCurrentTab() const;

    void attach(ScreenManager* manager) override;
    void onShow() override;
    bool usesTopBar() const override;
};