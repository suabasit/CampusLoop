#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "core/List.h"

class Post;

class PostQueueScreen : public Screen
{
private:
    ScrollView scroll;
    List<Post*> shown;
    int activeTab;
    int knownPosts;
    int knownFlags;
    bool dirty;

    PostQueueScreen(const PostQueueScreen& other) = delete;
    PostQueueScreen& operator=(const PostQueueScreen& other) = delete;

    void rebuild();
    Rectangle tabRect(float top, int index) const;
    Rectangle rowRect(float top, int index) const;
    std::string stateOf(const Post& post) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit PostQueueScreen(AppContext& context);

    void onShow() override;
};
