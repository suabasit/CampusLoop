#pragma once
#include "services/UserManager.h"
#include "services/RelationManager.h"
#include "services/GroupManager.h"
#include "services/PostManager.h"
#include "models/Chat.h"
#include "models/Post.h"
#include "models/Story.h"

class VisibilityService
{
private:
    const UserManager& users;
    const RelationManager& relations;
    const GroupManager* groups;
    const PostManager* posts;

public:
    VisibilityService(const UserManager& userManager, const RelationManager& relationManager);

    void setGroups(const GroupManager* manager);
    bool isGroupPost(const Post& post) const;
    void setPosts(const PostManager* manager);
    bool isArchivedPost(const Post& post) const;
    bool isLivePost(const Post& post) const;
    bool isMessageRequest(int viewerId, const Chat& chat) const;

    bool isBlockedBetween(int first, int second) const;
    bool canSeePerson(int viewerId, int otherId) const;
    bool canSeeContentOf(int viewerId, int ownerId) const;
    bool canSeePost(int viewerId, const Post& post) const;
    bool showInFeed(int viewerId, const Post& post) const;
    bool canSeeComment(int viewerId, int commentAuthorId, int postAuthorId) const;
    bool canSeeStory(int viewerId, const Story& story) const;
    bool showInStoryRow(int viewerId, int authorId) const;
};