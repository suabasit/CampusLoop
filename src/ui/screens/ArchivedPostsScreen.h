#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/PostGrid.h"

class ArchivedPostsScreen : public Screen
{
private:
    ScrollView scroll;
    PostGrid grid;
    int knownPosts;
    int knownFlags;

    ArchivedPostsScreen(const ArchivedPostsScreen& other) = delete;
    ArchivedPostsScreen& operator=(const ArchivedPostsScreen& other) = delete;

    void rebuild();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit ArchivedPostsScreen(AppContext& context);

    void onShow() override;
};
