#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Toggle.h"
#include "ui/widgets/Slider.h"

class SettingsScreen : public Screen
{
private:
    ScrollView scroll;
    Toggle themeToggle;
    Toggle fullToggle;
    Slider botSlider;
    Slider reminderSlider;
    Toggle calmToggle;
    Toggle desktopToggle;
    Slider quietStartSlider;
    Slider quietEndSlider;
    List<int> rowKinds;
    List<int> rowParams;

    SettingsScreen(const SettingsScreen& other) = delete;
    SettingsScreen& operator=(const SettingsScreen& other) = delete;

    void buildRows();
    float heightOf(int kind) const;
    float totalHeight() const;
    std::string textOf(int index) const;
    void perform(int index);
    void switchAccount(int accountId);
    void leaveAccount();
    void applyBotDelay(int seconds);
    void applyReminder(int minutes);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit SettingsScreen(AppContext& context);

    void onShow() override;
};