#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/CardList.h"

class StudyGroupScreen : public Screen
{
private:
    int groupId;
    ScrollView scroll;
    CardList list;
    TextBox postBox;
    Button postButton;
    Button membersButton;
    Button leaveButton;
    int knownPostCount;
    int knownGroupPosts;
    float layoutWidth;
    bool dirty;

    StudyGroupScreen(const StudyGroupScreen& other) = delete;
    StudyGroupScreen& operator=(const StudyGroupScreen& other) = delete;

    Group* findGroup() const;
    bool viewerCanPost() const;
    float composerH() const;
    void rebuild();
    void postNow();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    StudyGroupScreen(AppContext& context, int id);

    void onShow() override;
};