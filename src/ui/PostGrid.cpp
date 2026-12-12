#include "ui/PostGrid.h"
#include "ui/cards/PostCardFactory.h"
#include "ui/Viewport.h"

PostGrid::PostGrid()
{
}

PostGrid::~PostGrid()
{
    clear();
}

void PostGrid::clear()
{
    for (int i = 0; i < tiles.count(); i++)
    {
        delete tiles[i];
    }
    tiles.clear();
}

void PostGrid::fill(AppContext& app, ScreenManager& nav, const List<Post*>& posts)
{
    clear();
    for (int i = 0; i < posts.count(); i++)
    {
        tiles.add(PostCardFactory::create(app, nav, *posts[i]));
    }
}

int PostGrid::count() const
{
    return tiles.count();
}

float PostGrid::tileSize(float width) const
{
    return (width - 2.0f) / 3.0f;
}

float PostGrid::height(float width) const
{
    int rows = (tiles.count() + 2) / 3;
    return rows * (tileSize(width) + 1.0f);
}

void PostGrid::draw(float top, float width) const
{
    float size = tileSize(width);
    for (int i = 0; i < tiles.count(); i++)
    {
        float x = (i % 3) * (size + 1.0f);
        float y = top + (i / 3) * (size + 1.0f);
        tiles[i]->drawTile(Rectangle{ x, y, size, size });
    }
}

int PostGrid::hit(float top, float width) const
{
    float size = tileSize(width);
    for (int i = 0; i < tiles.count(); i++)
    {
        float x = (i % 3) * (size + 1.0f);
        float y = top + (i / 3) * (size + 1.0f);
        if (Viewport::over(Rectangle{ x, y, size, size }))
        {
            return tiles[i]->getPostId();
        }
    }
    return 0;
}