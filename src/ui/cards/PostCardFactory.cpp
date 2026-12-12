#include "ui/cards/PostCardFactory.h"
#include "ui/cards/PhotoPostCard.h"
#include "ui/cards/TextPostCard.h"
#include "ui/cards/CarouselPostCard.h"
#include "ui/cards/PollPostCard.h"
#include "ui/cards/NoticePostCard.h"
#include "ui/cards/LostFoundPostCard.h"
#include "ui/cards/EventPostCard.h"
#include "core/Exceptions.h"

PostCard* PostCardFactory::create(AppContext& app, ScreenManager& nav, Post& post)
{
    unsigned char tag = post.getTypeTag();
    int id = post.getId();
    if (tag == PostTypePhoto)
    {
        return new PhotoPostCard(app, nav, id);
    }
    if (tag == PostTypeText)
    {
        return new TextPostCard(app, nav, id);
    }
    if (tag == PostTypeCarousel)
    {
        return new CarouselPostCard(app, nav, id);
    }
    if (tag == PostTypePoll)
    {
        return new PollPostCard(app, nav, id);
    }
    if (tag == PostTypeNotice)
    {
        return new NoticePostCard(app, nav, id);
    }
    if (tag == PostTypeLostFound)
    {
        return new LostFoundPostCard(app, nav, id);
    }
    if (tag == PostTypeEvent)
    {
        return new EventPostCard(app, nav, id);
    }
    throw ValidationException("There is no card for this kind of post");
}