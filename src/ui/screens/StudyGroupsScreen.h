#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class StudyGroupsScreen : public Screen
{
private:
    TextBox nameBox;
    Button createButton;
    ScrollView scroll;
    List<int> ids;
    int knownGroups;

    StudyGroupsScreen(const StudyGroupsScreen& other) = delete;
    StudyGroupsScreen& operator=(const StudyGroupsScreen& other) = delete;

    void rebuild();
    void createNow();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit StudyGroupsScreen(AppContext& context);

    void onShow() override;
};