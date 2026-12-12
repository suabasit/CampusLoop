#pragma once
#include <string>
#include "raylib.h"
#include "ui/AppContext.h"
#include "models/Post.h"

class ScreenManager;

class PostCard
{
private:
    float width;
    float top;
    float bodyH;
    float captionHeight;
    float linkHeight;
    float totalHeight;
    double popStart;
    double revealStart;
    double lastPictureClick;
    bool detail;
    bool commentTapped;
    bool boardLink;

    PostCard(const PostCard& other) = delete;
    PostCard& operator=(const PostCard& other) = delete;

    Rectangle bodyBox() const;
    Rectangle authorBox() const;
    Rectangle moreBox() const;
    Rectangle heartBox() const;
    Rectangle commentBox() const;
    Rectangle saveBox() const;
    Rectangle captionBox() const;
    Rectangle linkBox() const;
    void likeNow(bool onlyAdd);
    std::string statusLine(const Post& post, const std::string& badge) const;
    void drawReveal() const;
    void saveNow();

protected:
    AppContext& app;
    ScreenManager& nav;
    int postId;

    PostCard(AppContext& context, ScreenManager& navigator, int id);

    Post* findPost() const;

    virtual float bodyHeight(float width) const = 0;
    virtual void drawBody(Rectangle area) const = 0;
    virtual bool updateBody(Rectangle area, bool pressed);
    virtual bool showsCaption() const;
    virtual bool likesOnDoubleClick() const;
    virtual bool opensDetailFromBody() const;
    bool opensBoard() const;

    void drawPicture(const std::string& name, Rectangle area) const;
    bool linkClicked(const std::string& text, float x, float y, float maxWidth, float size, float gap);

public:
    virtual ~PostCard();

    int getPostId() const;
    void setDetail(bool value);
    float measure(float newWidth);
    float getHeight() const;
    void setTop(float y);
    bool takeCommentTap();
    void setBoardLink(bool value);

    virtual void drawTile(Rectangle area) const;

    void update();
    void draw() const;
};