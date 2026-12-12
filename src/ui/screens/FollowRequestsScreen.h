#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"

class FollowRequestsScreen : public Screen
{
private:
    ScrollView scroll;
    List<int> ids;

    FollowRequestsScreen(const FollowRequestsScreen& other) = delete;
    FollowRequestsScreen& operator=(const FollowRequestsScreen& other) = delete;

    void load();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit FollowRequestsScreen(AppContext& context);

    void onShow() override;
};