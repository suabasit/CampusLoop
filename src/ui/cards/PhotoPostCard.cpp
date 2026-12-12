#include "ui/cards/PhotoPostCard.h"
#include "models/PhotoPost.h"

PhotoPostCard::PhotoPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

float PhotoPostCard::bodyHeight(float width) const
{
    return width;
}

void PhotoPostCard::drawBody(Rectangle area) const
{
    PhotoPost* post = static_cast<PhotoPost*>(findPost());
    if (post == nullptr)
    {
        return;
    }
    drawPicture(post->getImageName(), area);
}

bool PhotoPostCard::likesOnDoubleClick() const
{
    return true;
}

bool PhotoPostCard::opensDetailFromBody() const
{
    return false;
}

void PhotoPostCard::drawTile(Rectangle area) const
{
    PhotoPost* post = static_cast<PhotoPost*>(findPost());
    if (post == nullptr)
    {
        return;
    }
    drawPicture(post->getImageName(), area);
}