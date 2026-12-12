#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"

class StoryViewersScreen : public Screen
{
private:
    int storyId;
    ScrollView scroll;
    List<int> viewerIds;

    StoryViewersScreen(const StoryViewersScreen& other) = delete;
    StoryViewersScreen& operator=(const StoryViewersScreen& other) = delete;

    void load();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    StoryViewersScreen(AppContext& context, int story);

    void onShow() override;
};
