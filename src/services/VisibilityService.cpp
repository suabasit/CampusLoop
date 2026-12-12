#include "services/VisibilityService.h"

VisibilityService::VisibilityService(const UserManager& userManager, const RelationManager& relationManager)
    : users(userManager), relations(relationManager), groups(nullptr), posts(nullptr)
{
}

bool VisibilityService::isBlockedBetween(int first, int second) const
{
    return relations.blockedBetween(first, second);
}

bool VisibilityService::canSeePerson(int viewerId, int otherId) const
{
    if (viewerId == otherId)
    {
        return true;
    }
    return !isBlockedBetween(viewerId, otherId);
}

bool VisibilityService::canSeeContentOf(int viewerId, int ownerId) const
{
    if (viewerId == ownerId)
    {
        return true;
    }
    if (isBlockedBetween(viewerId, ownerId))
    {
        return false;
    }
    Account* owner = users.findById(ownerId);
    if (owner == nullptr)
    {
        return false;
    }
    return owner->canBeSeenBy(viewerId, users.isFollowing(viewerId, ownerId));
}

void VisibilityService::setGroups(const GroupManager* manager)
{
    groups = manager;
}

bool VisibilityService::isGroupPost(const Post& post) const
{
    if (groups == nullptr)
    {
        return false;
    }
    return groups->groupOfPost(post.getId()) != nullptr;
}

bool VisibilityService::canSeeComment(int viewerId, int commentAuthorId, int postAuthorId) const
{
    if (viewerId != commentAuthorId && isBlockedBetween(viewerId, commentAuthorId))
    {
        return false;
    }
    if (relations.has(postAuthorId, commentAuthorId, RelationRestrict))
    {
        if (viewerId == commentAuthorId)
        {
            return true;
        }
        if (viewerId == postAuthorId)
        {
            return true;
        }
        return false;
    }
    return true;
}


bool VisibilityService::canSeePost(int viewerId, const Post& post) const
{
    if (isArchivedPost(post) && viewerId != post.getAuthorId())
    {
        return false;
    }
    if (!isLivePost(post) && viewerId != post.getAuthorId())
    {
        return false;
    }
    if (groups != nullptr)
    {
        const Group* group = groups->groupOfPost(post.getId());
        if (group != nullptr)
        {
            if (isBlockedBetween(viewerId, post.getAuthorId()))
            {
                return false;
            }
            return group->isMember(viewerId);
        }
    }
    return canSeeContentOf(viewerId, post.getAuthorId());
}

bool VisibilityService::showInFeed(int viewerId, const Post& post) const
{
    if (isGroupPost(post) || isArchivedPost(post) || !isLivePost(post))
    {
        return false;
    }
    if (!canSeePost(viewerId, post))
    {
        return false;
    }
    if (relations.has(viewerId, post.getAuthorId(), RelationMute))
    {
        return false;
    }
    return true;
}
bool VisibilityService::canSeeStory(int viewerId, const Story& story) const
{
    return canSeeContentOf(viewerId, story.getAuthorId());
}

bool VisibilityService::showInStoryRow(int viewerId, int authorId) const
{
    if (viewerId == authorId)
    {
        return true;
    }
    if (!users.isFollowing(viewerId, authorId))
    {
        return false;
    }
    if (!canSeeContentOf(viewerId, authorId))
    {
        return false;
    }
    if (relations.has(viewerId, authorId, RelationMute))
    {
        return false;
    }
    return true;
}

void VisibilityService::setPosts(const PostManager* manager)
{
    posts = manager;
}

bool VisibilityService::isArchivedPost(const Post& post) const
{
    if (posts == nullptr)
    {
        return false;
    }
    return posts->isArchived(post.getId());
}

bool VisibilityService::isMessageRequest(int viewerId, const Chat& chat) const
{
    if (!chat.includes(viewerId))
    {
        return false;
    }
    int otherId = chat.otherUser(viewerId);
    if (users.isFollowing(viewerId, otherId))
    {
        return false;
    }
    if (chat.hasMessageFrom(viewerId))
    {
        return false;
    }
    return chat.messageCount() > 0;
}

bool VisibilityService::isLivePost(const Post& post) const
{
    return post.isLiveAt(Time::now());
}
