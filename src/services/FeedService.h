#pragma once
#include "core/List.h"
#include "models/Post.h"
#include "services/PostManager.h"
#include "services/UserManager.h"
#include "services/VisibilityService.h"
#include "services/SortOrder.h"

class FeedService
{
private:
    const PostManager& posts;
    const UserManager& users;
    const VisibilityService& rules;

public:
    FeedService(const PostManager& postManager, const UserManager& userManager, const VisibilityService& visibility);

    void collectNotices(int viewerId, List<Post*>& result) const;
    void collectFollowed(int viewerId, const SortOrder& order, List<Post*>& result) const;
};