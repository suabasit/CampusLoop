#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"

class ReportsScreen : public Screen
{
private:
    ScrollView scroll;
    List<int> postIds;
    List<int> reporterIds;
    List<std::string> reasons;
    List<long long> times;
    int knownReports;
    int knownPosts;

    ReportsScreen(const ReportsScreen& other) = delete;
    ReportsScreen& operator=(const ReportsScreen& other) = delete;

    Rectangle buttonRect(float y, int index) const;
    void rebuild();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit ReportsScreen(AppContext& context);

    void onShow() override;
};