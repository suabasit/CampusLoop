#pragma once
#include "core/List.h"
#include "ui/AppContext.h"
#include "ui/cards/PostCard.h"

class ScreenManager;

class PostGrid
{
private:
    List<PostCard*> tiles;

    PostGrid(const PostGrid& other) = delete;
    PostGrid& operator=(const PostGrid& other) = delete;

public:
    PostGrid();
    ~PostGrid();

    void clear();
    void fill(AppContext& app, ScreenManager& nav, const List<Post*>& posts);
    int count() const;
    float tileSize(float width) const;
    float height(float width) const;
    void draw(float top, float width) const;
    int hit(float top, float width) const;
};