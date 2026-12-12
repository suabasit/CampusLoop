#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "models/Story.h"

class StoryScreen : public Screen
{
private:
    List<int> authors;
    int startIndex;
    int authorIndex;
    List<int> storyIds;
    int storyIndex;
    float elapsed;
    bool started;
    bool finished;
    bool pressing;
    float holdTime;
    int highlightId;
    bool editing;
    TextBox replyBox;
    Button sendButton;
    Button viewersButton;
    Button closeButton;
    Button editButton;

    StoryScreen(const StoryScreen& other) = delete;
    StoryScreen& operator=(const StoryScreen& other) = delete;

    bool openAuthor(int index, bool fromStart);
    bool openHighlight();
    bool inHighlight() const;
    void showStory(int index);
    void goNext();
    void goBack();
    void finish();
    void sendReply();
    Story* current() const;
    bool isOwn() const;
    Rectangle pictureRect() const;
    float bottomTop() const;
    std::string timeLeftText(const Story& story) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    static constexpr float storySeconds = 5.0f;

    StoryScreen(AppContext& context, const List<int>& authorIds, int firstIndex);
    StoryScreen(AppContext& context, int highlight);

    void onShow() override;
    bool usesTopBar() const override;
};
