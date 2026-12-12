#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "models/Notification.h"

class NotificationScreen : public Screen
{
private:
    ScrollView scroll;
    Button markAllButton;
    Button clearButton;
    List<int> ids;
    int knownTotal;

    NotificationScreen(const NotificationScreen& other) = delete;
    NotificationScreen& operator=(const NotificationScreen& other) = delete;

    void rebuild();
    void open(int notificationId);
    void handleTaps();
    void drawRow(const Notification& item, float y) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit NotificationScreen(AppContext& context);

    void onShow() override;
    bool usesTopBar() const override;
};