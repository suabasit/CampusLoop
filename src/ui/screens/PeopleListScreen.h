#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"

class PeopleListScreen : public Screen
{
private:
    int ownerId;
    bool followers;
    TextBox searchBox;
    ScrollView scroll;
    List<int> allIds;
    List<int> shownIds;
    std::string lastQuery;
    bool available;

    PeopleListScreen(const PeopleListScreen& other) = delete;
    PeopleListScreen& operator=(const PeopleListScreen& other) = delete;

    void load();
    void filter();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    PeopleListScreen(AppContext& context, int owner, bool showFollowers);

    void onShow() override;
};