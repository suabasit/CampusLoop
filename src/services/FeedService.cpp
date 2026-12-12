#include "services/FeedService.h"
#include "services/NewestOrder.h"

FeedService::FeedService(const PostManager& postManager, const UserManager& userManager, const VisibilityService& visibility)
    : posts(postManager), users(userManager), rules(visibility)
{
}

void FeedService::collectNotices(int viewerId, List<Post*>& result) const
{
    for (int i = 0; i < posts.count(); i++)
    {
        Post* post = posts.at(i);
        if (post->getTypeTag() == PostTypeNotice && rules.showInFeed(viewerId, *post))
        {
            result.add(post);
        }
    }
    NewestOrder newest;
    newest.apply(result);
}

void FeedService::collectFollowed(int viewerId, const SortOrder& order, List<Post*>& result) const
{
    for (int i = 0; i < posts.count(); i++)
    {
        Post* post = posts.at(i);
        if (post->getTypeTag() == PostTypeNotice)
        {
            continue;
        }
        int authorId = post->getAuthorId();
        bool mine = authorId == viewerId;
        if (!mine && !users.isFollowing(viewerId, authorId))
        {
            continue;
        }
        if (!rules.showInFeed(viewerId, *post))
        {
            continue;
        }
        if (!order.allows(*post, viewerId))
        {
            continue;
        }
        result.add(post);
    }
    order.apply(result);
}