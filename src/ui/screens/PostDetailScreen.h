#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/cards/PostCard.h"
#include "models/Comment.h"

class PostDetailScreen : public Screen
{
private:
    struct RowRects
    {
        Rectangle heart;
        Rectangle reply;
        Rectangle toggle;
        Rectangle remove;
        bool hasToggle;
        bool hasRemove;
        std::string toggleText;
    };

    int postId;
    PostCard* card;
    ScrollView scroll;
    TextBox commentBox;
    Button sendButton;
    List<int> rowIds;
    List<int> rowDepths;
    List<float> rowHeights;
    List<int> collapsed;
    int replyTarget;
    int knownCount;
    float layoutWidth;
    float cardHeight;
    float rowsHeight;
    bool dirty;
    bool scrollToEnd;

    PostDetailScreen(const PostDetailScreen& other) = delete;
    PostDetailScreen& operator=(const PostDetailScreen& other) = delete;

    float inputHeight() const;
    float indentOf(int depth) const;
    float textWidthFor(int depth) const;
    float firstRowY() const;
    Rectangle cancelReplyRect() const;
    RowRects actionRects(const Comment& comment, float x, float y) const;

    void createCard();
    void addRows(Comment* comment, int depth, int postAuthorId, int viewerId);
    void buildRows();
    void relayout();
    void placeControls();
    void sendNow();
    void drawRow(int index, float y) const;
    bool pressRow(int index, float y);

    bool linkClicked(const Comment& comment, float x, float y, float width);

protected:
    void updateContent() override;
    void drawContent() const override;

public:
    PostDetailScreen(AppContext& context, int id);
    ~PostDetailScreen();

    void onShow() override;
};