#include "services/FollowingOnlyOrder.h"

bool FollowingOnlyOrder::operator()(const Post& first, const Post& second) const
{
    return first > second;
}

bool FollowingOnlyOrder::allows(const Post& post, int viewerId) const
{
    return post.getAuthorId() != viewerId;
}

std::string FollowingOnlyOrder::name() const
{
    return "Following";
}