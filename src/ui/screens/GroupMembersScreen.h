#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class GroupMembersScreen : public Screen
{
private:
    struct RowInfo
    {
        int roleCode;
        bool canRemove;
        bool canChange;
    };

    int groupId;
    ScrollView scroll;
    TextBox addBox;
    Button addButton;
    List<int> ids;
    int knownCount;

    GroupMembersScreen(const GroupMembersScreen& other) = delete;
    GroupMembersScreen& operator=(const GroupMembersScreen& other) = delete;

    Group* findGroup() const;
    float stripH() const;
    RowInfo infoFor(int userId) const;
    Rectangle removeRect(float y) const;
    Rectangle roleRect(float y) const;
    void rebuild();
    void addMemberNow();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    GroupMembersScreen(AppContext& context, int id);

    void onShow() override;
};