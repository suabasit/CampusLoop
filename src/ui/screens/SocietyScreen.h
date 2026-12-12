#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/PostGrid.h"

class SocietyScreen : public Screen
{
private:
    int societyId;
    int groupId;
    ScrollView scroll;
    Button joinButton;
    Button membersButton;
    Button followButton;
    PostGrid grid;
    List<int> committee;
    int knownPostCount;
    int knownMembers;
    float layoutWidth;
    float descHeight;
    float buttonsOff;
    float committeeOff;
    float gridOff;
    float eventOff;
    int nextEventId;
    bool dirty;

    SocietyScreen(const SocietyScreen& other) = delete;
    SocietyScreen& operator=(const SocietyScreen& other) = delete;

    Group* findGroup() const;
    bool isOwnPage() const;
    void rebuild();
    void relayout();
    void placeButtons(float top);
    void onJoin();
    void handleTaps(float top);
    Rectangle eventRect(float top) const;

protected:
    void updateContent() override;
    void drawContent() const override;

public:
    SocietyScreen(AppContext& context, int id);

    void onShow() override;
};