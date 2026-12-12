#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "services/InsightsService.h"

class InsightsScreen : public Screen
{
private:
    int userId;
    InsightsService service;
    InsightsReport report;
    ScrollView scroll;

    InsightsScreen(const InsightsScreen& other) = delete;
    InsightsScreen& operator=(const InsightsScreen& other) = delete;

    float typesTop() const;
    float postsTop() const;
    Rectangle postRow(int index, float top) const;

    void drawTotals(float top) const;
    void drawWeek(float top) const;
    void drawTypes(float top) const;
    void drawTopPosts(float top) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    InsightsScreen(AppContext& context, int id);

    void onShow() override;
};
