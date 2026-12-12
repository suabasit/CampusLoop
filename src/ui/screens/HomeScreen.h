#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/cards/PostCard.h"
#include "ui/StoryRow.h"
#include "services/NewestOrder.h"
#include "services/MostLikedOrder.h"
#include "services/FollowingOnlyOrder.h"

class HomeScreen : public Screen
{
private:
    static constexpr int pageSize = 10;

    ScrollView scroll;
    Button orderButtons[3];
    NewestOrder newest;
    MostLikedOrder mostLiked;
    FollowingOnlyOrder followingOnly;
    const SortOrder* order;
    int orderIndex;
    List<PostCard*> cards;
    int shown;
    int totalFollowed;
    int knownPostCount;
    int knownFlags;
    float layoutWidth;
    bool dirty;
    float scrolledDistance;
    float lastScrollY;
    bool calmReminded;
    StoryRow storyRow;

    void watchScrolling();

    HomeScreen(const HomeScreen& other) = delete;
    HomeScreen& operator=(const HomeScreen& other) = delete;

    void clearCards();
    void refresh();
    void relayout();
    void chooseOrder(int index);
    bool handleStoryRow(float rowTop);
    void openStories(int index);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit HomeScreen(AppContext& context);
    ~HomeScreen();

    void onShow() override;
    bool usesTopBar() const override;
};