#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/CardList.h"

class CampusScreen : public Screen
{
private:
    ScrollView scroll;
    static constexpr int tabCount = 3;

    Button tabButtons[tabCount];
    CardList list;
    int tab;
    int knownPostCount;
    float layoutWidth;
    bool dirty;

    CampusScreen(const CampusScreen& other) = delete;
    CampusScreen& operator=(const CampusScreen& other) = delete;

    void rebuild();
    static void sortEvents(List<Post*>& events);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit CampusScreen(AppContext& context);

    void onShow() override;
};