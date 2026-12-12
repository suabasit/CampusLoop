#pragma once
#include "ui/screens/Screen.h"
#include "services/AchievementService.h"

class AchievementsScreen : public Screen
{
private:
    int userId;
    AchievementService service;
    BadgeStats stats;

    AchievementsScreen(const AchievementsScreen& other) = delete;
    AchievementsScreen& operator=(const AchievementsScreen& other) = delete;

protected:
    void updateContent() override;
    void drawContent() const override;

public:
    AchievementsScreen(AppContext& context, int id);

    void onShow() override;
};