#include "services/InteractionService.h"
#include "services/DeletePostAction.h"
#include "services/UnsendMessageAction.h"
#include "services/ReactAction.h"
#include "core/Exceptions.h"
#include "models/PollPost.h"
#include "models/LostFoundPost.h"
#include "models/EventPost.h"
#include "models/PostFactory.h"


InteractionService::InteractionService(UserManager& userManager, PostManager& postManager, ChatManager& chatManager, NotificationManager& notificationManager, RelationManager& relationManager, ImageStore& imageStore, EventBus& eventBus, UndoManager& undoManager, BotService& botService)
    : users(userManager), posts(postManager), chats(chatManager), notes(notificationManager),
    relations(relationManager), images(imageStore), bus(eventBus), undo(undoManager),
    bots(botService), rules(userManager, relationManager), groups(nullptr), reports(nullptr), stories(nullptr)
{
    rules.setPosts(&postManager);
}

Account* InteractionService::requireAccount(int id) const
{
    Account* account = users.findById(id);
    if (account == nullptr)
    {
        throw PermissionException("That account does not exist");
    }
    return account;
}

Post* InteractionService::visiblePost(int viewerId, int postId) const
{
    Post* post = posts.findById(postId);
    if (post == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (!rules.canSeePost(viewerId, *post))
    {
        throw PermissionException("You cannot see this post");
    }
    return post;
}

void InteractionService::eraseNow(int postId, int actorId)
{
    List<Comment*> detached;
    posts.detachCommentsOf(postId, detached);
    Post* removed = posts.detachPost(postId);
    if (removed == nullptr)
    {
        for (int i = 0; i < detached.count(); i++)
        {
            delete detached[i];
        }
        return;
    }
    DeletePostAction action(posts, notes, images, bus, removed, detached, actorId);
    action.commit();
}

Student* InteractionService::signUpStudent(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& studentId)
{
    Student* student = users.signUpStudent(username, displayName, password, studentId);
    bus.publish(Event(EventSignUp, student->getId(), 0, 0, student->getUsername()));
    return student;
}

Account* InteractionService::login(const std::string& username, const std::string& password)
{
    Account* account = users.login(username, password);
    if (account->needsPasswordUpgrade())
    {
        account->setPassword(password);
        users.markChanged();
    }
    chats.markDeliveredTo(account->getId());
    bus.publish(Event(EventLogin, account->getId(), 0, 0, account->getUsername()));
    return account;
}

void InteractionService::logout(int userId)
{
    bus.publish(Event(EventLogout, userId, 0, 0, ""));
}

void InteractionService::store(Post* post)
{
    if (post == nullptr)
    {
        throw ValidationException("There is no post to publish");
    }
    if (users.findById(post->getAuthorId()) == nullptr)
    {
        delete post;
        throw ValidationException("The author of this post does not exist");
    }
    try
    {
        posts.addPost(post);
    }
    catch (...)
    {
        delete post;
        throw;
    }
}

Post* InteractionService::publish(Post* post)
{
    store(post);
    announce(post);
    return post;
}

void InteractionService::announce(Post* post)
{
    int authorId = post->getAuthorId();
    int postId = post->getId();
    bus.publish(Event(EventPostCreated, authorId, authorId, postId, post->getTypeName()));

    if (post->getTypeTag() == PostTypeNotice)
    {
        for (int i = 0; i < users.count(); i++)
        {
            int userId = users.at(i)->getId();
            if (userId != authorId)
            {
                bus.publish(Event(EventNotice, authorId, userId, postId, ""));
            }
        }
    }
}

void InteractionService::deletePost(int requesterId, int postId)
{
    requireAccount(requesterId);
    Post* post = posts.findById(postId);
    if (post == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (!canDelete(requesterId, *post))
    {
        throw PermissionException("You cannot delete this post");
    }

    List<Comment*> detached;
    posts.detachCommentsOf(postId, detached);
    Post* removed = posts.detachPost(postId);
    DeletePostAction* action = new DeletePostAction(posts, notes, images, bus, removed, detached, requesterId);
    undo.schedule(action, 5);
}

void InteractionService::deleteAccount(int requesterId, int accountId)
{
    Account* requester = requireAccount(requesterId);
    Account* target = users.findById(accountId);
    if (target == nullptr)
    {
        throw ValidationException("That account no longer exists");
    }
    if (requesterId != accountId && !requester->canDeleteAnyPost())
    {
        throw PermissionException("You cannot delete this account");
    }

    undo.finishNow();

    List<Post*> mine;
    posts.collectByAuthor(accountId, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        eraseNow(mine[i]->getId(), requesterId);
    }

    posts.removeTracesOf(accountId);
    removeGroupsOf(accountId);
    if (reports != nullptr)
    {
        reports->removeByReporter(accountId);
    }
    if (stories != nullptr)
    {
        List<std::string> pictures;
        stories->removeByAuthor(accountId, pictures);
        for (int i = 0; i < pictures.count(); i++)
        {
            images.removeFile(pictures[i]);
        }
        stories->forgetViewer(accountId);
    }
    chats.removeChatsOf(accountId);
    notes.removeInvolving(accountId);
    relations.removeInvolving(accountId);
    users.removeAccount(accountId);

    bus.publish(Event(EventAccountDeleted, requesterId, accountId, 0, ""));
}

bool InteractionService::togglePostLike(int viewerId, int postId)
{
    requireAccount(viewerId);
    Post* post = visiblePost(viewerId, postId);
    bool liked = post->toggleLike(viewerId);
    posts.markChanged();
    if (liked)
    {
        bus.publish(Event(EventLike, viewerId, post->getAuthorId(), post->getId(), ""));
    }
    return liked;
}

bool InteractionService::toggleCommentLike(int viewerId, int commentId)
{
    requireAccount(viewerId);
    Comment* comment = posts.findComment(commentId);
    if (comment == nullptr)
    {
        throw ValidationException("That comment no longer exists");
    }
    visiblePost(viewerId, comment->getPostId());
    bool liked = comment->toggleLike(viewerId);
    posts.markChanged();
    return liked;
}

Comment* InteractionService::addComment(int viewerId, int postId, const std::string& text)
{
    requireAccount(viewerId);
    Post* post = visiblePost(viewerId, postId);
    Comment* comment = posts.addComment(postId, viewerId, text);
    bus.publish(Event(EventComment, viewerId, post->getAuthorId(), postId, ""));
    return comment;
}

Comment* InteractionService::addReply(int viewerId, int commentId, const std::string& text)
{
    requireAccount(viewerId);
    Comment* parent = posts.findComment(commentId);
    if (parent == nullptr)
    {
        throw ValidationException("That comment no longer exists");
    }
    visiblePost(viewerId, parent->getPostId());
    int parentAuthor = parent->getAuthorId();
    int postId = parent->getPostId();
    Comment* reply = posts.addReply(commentId, viewerId, text);
    bus.publish(Event(EventComment, viewerId, parentAuthor, postId, "reply"));
    return reply;
}

void InteractionService::deleteComment(int viewerId, int commentId)
{
    Account* viewer = requireAccount(viewerId);
    Comment* comment = posts.findComment(commentId);
    if (comment == nullptr)
    {
        throw ValidationException("That comment no longer exists");
    }
    if (comment->getAuthorId() != viewerId && !viewer->canDeleteAnyPost())
    {
        throw PermissionException("You cannot delete this comment");
    }
    posts.removeComment(commentId);
}

FollowStatus InteractionService::follow(int viewerId, int targetId)
{
    requireAccount(viewerId);
    if (rules.isBlockedBetween(viewerId, targetId))
    {
        throw PermissionException("You cannot follow this account");
    }
    FollowStatus status = users.follow(viewerId, targetId);
    if (status == FollowPending)
    {
        bus.publish(Event(EventFollowRequest, viewerId, targetId, 0, ""));
    }
    else
    {
        bus.publish(Event(EventFollow, viewerId, targetId, 0, ""));
    }
    return status;
}

void InteractionService::unfollow(int viewerId, int targetId)
{
    users.unfollow(viewerId, targetId);
}

void InteractionService::acceptRequest(int ownerId, int requesterId)
{
    users.acceptRequest(requesterId, ownerId);
    bus.publish(Event(EventFollowAccepted, ownerId, requesterId, 0, ""));
}

void InteractionService::declineRequest(int ownerId, int requesterId)
{
    users.declineRequest(requesterId, ownerId);
}

void InteractionService::block(int ownerId, int targetId)
{
    requireAccount(ownerId);
    requireAccount(targetId);
    relations.add(ownerId, targetId, RelationBlock);
    users.unfollow(ownerId, targetId);
    users.unfollow(targetId, ownerId);
    notes.removeBetween(ownerId, targetId);
    bus.publish(Event(EventInboxChanged, ownerId, ownerId, 0, ""));
}

void InteractionService::unblock(int ownerId, int targetId)
{
    relations.remove(ownerId, targetId, RelationBlock);
}

void InteractionService::mute(int ownerId, int targetId)
{
    requireAccount(ownerId);
    requireAccount(targetId);
    relations.add(ownerId, targetId, RelationMute);
}

void InteractionService::unmute(int ownerId, int targetId)
{
    relations.remove(ownerId, targetId, RelationMute);
}

void InteractionService::restrict(int ownerId, int targetId)
{
    requireAccount(ownerId);
    requireAccount(targetId);
    relations.add(ownerId, targetId, RelationRestrict);
}

void InteractionService::unrestrict(int ownerId, int targetId)
{
    relations.remove(ownerId, targetId, RelationRestrict);
}

Chat* InteractionService::openChat(int viewerId, int otherId)
{
    requireAccount(viewerId);
    if (users.findById(otherId) == nullptr)
    {
        throw ValidationException("That account does not exist");
    }
    if (rules.isBlockedBetween(viewerId, otherId))
    {
        throw PermissionException("You cannot message this account");
    }
    return chats.openChat(viewerId, otherId);
}

Message* InteractionService::sendText(int senderId, int chatId, const std::string& text)
{
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    if (!chat->includes(senderId))
    {
        throw PermissionException("You are not part of this chat");
    }
    int otherId = chat->otherUser(senderId);
    if (rules.isBlockedBetween(senderId, otherId))
    {
        throw PermissionException("You cannot message this account");
    }
    Message* message = chats.sendText(chatId, senderId, text);
    bus.publish(Event(EventMessage, senderId, otherId, chatId, ""));
    bots.onUserMessage(chatId, senderId);
    return message;
}

Message* InteractionService::sendPhoto(int senderId, int chatId, const std::string& imageName)
{
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    if (!chat->includes(senderId))
    {
        throw PermissionException("You are not part of this chat");
    }
    int otherId = chat->otherUser(senderId);
    if (rules.isBlockedBetween(senderId, otherId))
    {
        throw PermissionException("You cannot message this account");
    }
    Message* message = chats.sendPhoto(chatId, senderId, imageName);
    bus.publish(Event(EventMessage, senderId, otherId, chatId, ""));
    bots.onUserMessage(chatId, senderId);
    return message;
}

void InteractionService::saveAllIfChanged()
{
    undo.finishNow();
    if (groups != nullptr)
    {
        groups->pruneMissingPosts(posts);
    }
    if (reports != nullptr)
    {
        reports->pruneMissingPosts(posts);
    }
    users.saveIfChanged();
    posts.saveIfChanged();
    chats.saveIfChanged();
    notes.saveIfChanged();
    relations.saveIfChanged();
    if (groups != nullptr)
    {
        groups->saveIfChanged();
    }
    if (reports != nullptr)
    {
        reports->saveIfChanged();
    }
    if (stories != nullptr)
    {
        stories->saveIfChanged();
    }
}

void InteractionService::autoSave()
{
    users.saveIfChanged();
    posts.saveIfChanged();
    chats.saveIfChanged();
    notes.saveIfChanged();
    relations.saveIfChanged();
    if (groups != nullptr)
    {
        groups->saveIfChanged();
    }
    if (reports != nullptr)
    {
        reports->saveIfChanged();
    }
    if (stories != nullptr)
    {
        stories->saveIfChanged();
    }
}

void InteractionService::votePoll(int viewerId, int postId, int optionIndex)
{
    requireAccount(viewerId);
    Post* post = visiblePost(viewerId, postId);
    PollPost* poll = dynamic_cast<PollPost*>(post);
    if (poll == nullptr)
    {
        throw ValidationException("That post is not a poll");
    }
    poll->vote(viewerId, optionIndex);
    posts.markChanged();
}

void InteractionService::claimItem(int viewerId, int postId)
{
    requireAccount(viewerId);
    Post* post = visiblePost(viewerId, postId);
    LostFoundPost* item = dynamic_cast<LostFoundPost*>(post);
    if (item == nullptr)
    {
        throw ValidationException("That post is not a lost and found item");
    }
    item->claim(viewerId);
    posts.markChanged();
}

void InteractionService::respondEvent(int viewerId, int postId, int answer)
{
    requireAccount(viewerId);
    Post* post = visiblePost(viewerId, postId);
    EventPost* event = dynamic_cast<EventPost*>(post);
    if (event == nullptr)
    {
        throw ValidationException("That post is not an event");
    }
    event->respond(viewerId, answer);
    posts.markChanged();
}

Collection* InteractionService::requireOwnCollection(int viewerId, int collectionId) const
{
    if (groups == nullptr)
    {
        throw ValidationException("Saving is not available");
    }
    Collection* collection = groups->findCollection(collectionId);
    if (collection == nullptr)
    {
        throw ValidationException("That collection no longer exists");
    }
    if (collection->getOwnerId() != viewerId)
    {
        throw PermissionException("That collection is not yours");
    }
    return collection;
}

bool InteractionService::toggleSave(int viewerId, int postId)
{
    requireAccount(viewerId);
    if (groups == nullptr)
    {
        throw ValidationException("Saving is not available");
    }
    if (groups->isSaved(viewerId, postId))
    {
        groups->unsaveEverywhere(viewerId, postId);
        return false;
    }
    visiblePost(viewerId, postId);
    groups->savePost(viewerId, postId);
    return true;
}

void InteractionService::toggleInCollection(int viewerId, int postId, int collectionId)
{
    requireAccount(viewerId);
    Collection* collection = requireOwnCollection(viewerId, collectionId);
    if (collection->hasPost(postId))
    {
        groups->removeFromCollection(collectionId, postId);
        return;
    }
    visiblePost(viewerId, postId);
    groups->addToCollection(collectionId, postId);
}

Collection* InteractionService::createCollection(int viewerId, const std::string& name, int firstPostId)
{
    requireAccount(viewerId);
    if (groups == nullptr)
    {
        throw ValidationException("Saving is not available");
    }
    if (firstPostId > 0)
    {
        visiblePost(viewerId, firstPostId);
    }
    Collection* collection = groups->createCollection(viewerId, name);
    if (firstPostId > 0)
    {
        groups->addToCollection(collection->getId(), firstPostId);
    }
    return collection;
}

void InteractionService::deleteCollection(int viewerId, int collectionId)
{
    requireAccount(viewerId);
    Collection* collection = requireOwnCollection(viewerId, collectionId);
    if (collection->isMainList())
    {
        throw ValidationException("All saved cannot be deleted");
    }
    groups->removeCollection(collectionId);
}

void InteractionService::editCaption(int viewerId, int postId, const std::string& text)
{
    requireAccount(viewerId);
    Post* post = posts.findById(postId);
    if (post == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (post->getAuthorId() != viewerId)
    {
        throw PermissionException("Only the author can edit this post");
    }
    post->setCaption(text);
    posts.noteChanged();
}

void InteractionService::markNotificationRead(int viewerId, int notificationId)
{
    Notification* item = notes.findById(notificationId);
    if (item == nullptr)
    {
        return;
    }
    if (item->getRecipientId() != viewerId || item->isRead())
    {
        return;
    }
    notes.markRead(notificationId);
    bus.publish(Event(EventInboxChanged, viewerId, viewerId, 0, ""));
}

void InteractionService::markAllNotificationsRead(int viewerId)
{
    if (notes.unreadCountFor(viewerId) == 0)
    {
        return;
    }
    notes.markAllRead(viewerId);
    bus.publish(Event(EventInboxChanged, viewerId, viewerId, 0, ""));
}

void InteractionService::clearNotifications(int viewerId)
{
    List<Notification*> mine;
    notes.collectFor(viewerId, mine);
    if (mine.isEmpty())
    {
        return;
    }
    notes.clearFor(viewerId);
    bus.publish(Event(EventInboxChanged, viewerId, viewerId, 0, ""));
}

void InteractionService::markChatSeen(int viewerId, int chatId)
{
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        return;
    }
    if (!chat->includes(viewerId) || chat->unreadCountFor(viewerId) == 0)
    {
        return;
    }
    chats.markSeen(chatId, viewerId);
    bus.publish(Event(EventInboxChanged, viewerId, viewerId, chatId, ""));
}

void InteractionService::attachGroups(GroupManager* manager)
{
    groups = manager;
    rules.setGroups(manager);
}

void InteractionService::attachStories(StoryManager* manager)
{
    stories = manager;
}

StoryManager& InteractionService::requireStories() const
{
    if (stories == nullptr)
    {
        throw ValidationException("Stories are not available");
    }
    return *stories;
}

Story* InteractionService::visibleStory(int viewerId, int storyId) const
{
    Story* story = requireStories().findById(storyId);
    if (story == nullptr)
    {
        throw ValidationException("That story no longer exists");
    }
    if (!rules.canSeeStory(viewerId, *story))
    {
        throw PermissionException("You cannot see this story");
    }
    return story;
}

Highlight* InteractionService::ownHighlight(int ownerId, int highlightId) const
{
    Highlight* highlight = requireStories().findHighlight(highlightId);
    if (highlight == nullptr)
    {
        throw ValidationException("That highlight no longer exists");
    }
    if (highlight->getOwnerId() != ownerId)
    {
        throw PermissionException("You can only change your own highlights");
    }
    return highlight;
}

void InteractionService::checkOwnStories(int ownerId, const List<int>& storyIds) const
{
    if (storyIds.isEmpty())
    {
        throw ValidationException("Pick at least one story");
    }
    StoryManager& manager = requireStories();
    for (int i = 0; i < storyIds.count(); i++)
    {
        Story* story = manager.findById(storyIds[i]);
        if (story == nullptr)
        {
            throw ValidationException("One of those stories no longer exists");
        }
        if (story->getAuthorId() != ownerId)
        {
            throw PermissionException("A highlight can only hold your own stories");
        }
    }
}

Highlight* InteractionService::createHighlight(int ownerId, const std::string& name, const List<int>& storyIds)
{
    requireAccount(ownerId);
    checkOwnStories(ownerId, storyIds);
    Highlight* highlight = new Highlight(ownerId, name);
    try
    {
        highlight->setStories(storyIds);
    }
    catch (...)
    {
        delete highlight;
        throw;
    }
    requireStories().addHighlight(highlight);
    return highlight;
}

void InteractionService::updateHighlight(int ownerId, int highlightId, const std::string& name, const List<int>& storyIds)
{
    requireAccount(ownerId);
    Highlight* highlight = ownHighlight(ownerId, highlightId);
    checkOwnStories(ownerId, storyIds);
    std::string oldName = highlight->getName();
    highlight->setName(name);
    try
    {
        highlight->setStories(storyIds);
    }
    catch (...)
    {
        highlight->setName(oldName);
        throw;
    }
    requireStories().markChanged();
}

void InteractionService::deleteHighlight(int ownerId, int highlightId)
{
    requireAccount(ownerId);
    ownHighlight(ownerId, highlightId);
    requireStories().removeHighlight(highlightId);
}

Story* InteractionService::postStory(int authorId, const std::string& imageName, const std::string& caption)
{
    requireAccount(authorId);
    StoryManager& manager = requireStories();
    Story* story = new Story(authorId, imageName, caption);
    manager.add(story);
    bus.publish(Event(EventStoryPosted, authorId, 0, story->getId(), ""));
    return story;
}

void InteractionService::viewStory(int viewerId, int storyId)
{
    requireAccount(viewerId);
    Story* story = visibleStory(viewerId, storyId);
    if (!story->isActive() && story->getAuthorId() != viewerId)
    {
        throw ValidationException("This story has expired");
    }
    requireStories().noteSeen(*story, viewerId);
}

Message* InteractionService::replyToStory(int senderId, int storyId, const std::string& text)
{
    requireAccount(senderId);
    Story* story = visibleStory(senderId, storyId);
    int ownerId = story->getAuthorId();
    if (ownerId == senderId)
    {
        throw ValidationException("You cannot reply to your own story");
    }
    if (!story->isActive())
    {
        throw ValidationException("This story has expired");
    }
    Chat* chat = openChat(senderId, ownerId);
    Message* message = chats.sendStoryReply(chat->getId(), senderId, storyId, text);
    bus.publish(Event(EventStoryReply, senderId, ownerId, storyId, ""));
    bus.publish(Event(EventMessage, senderId, ownerId, chat->getId(), ""));
    bots.onUserMessage(chat->getId(), senderId);
    return message;
}

Group* InteractionService::requireGroup(int groupId) const
{
    if (groups == nullptr)
    {
        throw ValidationException("Groups are not available");
    }
    Group* group = groups->findById(groupId);
    if (group == nullptr)
    {
        throw ValidationException("That group no longer exists");
    }
    return group;
}

bool InteractionService::canDelete(int viewerId, const Post& post) const
{
    if (post.getAuthorId() == viewerId)
    {
        return true;
    }
    Account* viewer = users.findById(viewerId);
    if (viewer != nullptr && viewer->canDeleteAnyPost())
    {
        return true;
    }
    if (groups != nullptr)
    {
        const Group* group = groups->groupOfPost(post.getId());
        if (group != nullptr)
        {
            int code = group->roleOf(viewerId);
            if (code >= 0 && Role::forCode(code).canRemovePosts())
            {
                return true;
            }
        }
    }
    return false;
}

void InteractionService::deleteGroupNow(int groupId, int actorId)
{
    Group* group = requireGroup(groupId);
    List<int> postIds;
    for (int i = 0; i < group->postCount(); i++)
    {
        postIds.add(group->postIdAt(i));
    }
    for (int i = 0; i < postIds.count(); i++)
    {
        eraseNow(postIds[i], actorId);
    }
    groups->remove(groupId);
}

void InteractionService::removeGroupsOf(int accountId)
{
    if (groups == nullptr)
    {
        return;
    }
    List<int> owned;
    groups->collectOwnedIds(accountId, owned);
    for (int i = 0; i < owned.count(); i++)
    {
        deleteGroupNow(owned[i], accountId);
    }
    groups->removeUser(accountId);
}

Group* InteractionService::createStudyGroup(int viewerId, const std::string& name, const std::string& about)
{
    requireAccount(viewerId);
    if (groups == nullptr)
    {
        throw ValidationException("Groups are not available");
    }
    Group* group = groups->createStudy(viewerId, name, about);
    bus.publish(Event(EventGroup, viewerId, viewerId, group->getId(), "created " + group->getName()));
    return group;
}

void InteractionService::joinSociety(int viewerId, int societyId)
{
    requireAccount(viewerId);
    Account* society = requireAccount(societyId);
    if (society->getTypeTag() != TypeSociety)
    {
        throw ValidationException("That account is not a society");
    }
    if (groups == nullptr)
    {
        throw ValidationException("Groups are not available");
    }
    if (rules.isBlockedBetween(viewerId, societyId))
    {
        throw PermissionException("You cannot join this society");
    }
    Group* group = groups->societyGroupFor(societyId, society->getDisplayName());
    if (group->isMember(viewerId))
    {
        throw ValidationException("You are already a member");
    }
    group->addMember(viewerId);
    groups->markChanged();
    bus.publish(Event(EventGroup, viewerId, societyId, group->getId(), "joined"));
}

void InteractionService::leaveGroup(int viewerId, int groupId)
{
    requireAccount(viewerId);
    Group* group = requireGroup(groupId);
    if (group->getOwnerId() == viewerId)
    {
        throw ValidationException("The owner cannot leave. Delete the group instead");
    }
    group->removeMember(viewerId);
    groups->markChanged();
    bus.publish(Event(EventGroup, viewerId, group->getOwnerId(), groupId, "left"));
}

void InteractionService::addGroupMember(int actorId, int groupId, const std::string& username)
{
    requireAccount(actorId);
    Group* group = requireGroup(groupId);
    int actorCode = group->roleOf(actorId);
    if (actorCode < 0 || !Role::forCode(actorCode).canInvite())
    {
        throw PermissionException("You cannot add members to this group");
    }
    Account* target = users.findByUsername(username);
    if (target == nullptr)
    {
        throw ValidationException("No account has that username");
    }
    if (rules.isBlockedBetween(actorId, target->getId()))
    {
        throw PermissionException("You cannot add this account");
    }
    group->addMember(target->getId());
    groups->markChanged();
    bus.publish(Event(EventGroup, actorId, target->getId(), groupId, "added"));
}

void InteractionService::removeGroupMember(int actorId, int groupId, int userId)
{
    requireAccount(actorId);
    Group* group = requireGroup(groupId);
    int actorCode = group->roleOf(actorId);
    int targetCode = group->roleOf(userId);
    if (actorCode < 0 || targetCode < 0)
    {
        throw ValidationException("That person is not in this group");
    }
    if (!Role::forCode(actorCode).canRemove(Role::forCode(targetCode)))
    {
        throw PermissionException("You cannot remove this member");
    }
    group->removeMember(userId);
    groups->markChanged();
    bus.publish(Event(EventGroup, actorId, userId, groupId, "removed"));
}

void InteractionService::setGroupRole(int actorId, int groupId, int userId, int roleCode)
{
    requireAccount(actorId);
    Group* group = requireGroup(groupId);
    int actorCode = group->roleOf(actorId);
    if (actorCode < 0 || !Role::forCode(actorCode).canChangeRoles())
    {
        throw PermissionException("You cannot change roles in this group");
    }
    group->setRole(userId, roleCode);
    groups->markChanged();
    bus.publish(Event(EventGroup, actorId, userId, groupId, "role changed"));
}

void InteractionService::deleteGroup(int actorId, int groupId)
{
    Account* actor = requireAccount(actorId);
    Group* group = requireGroup(groupId);
    if (group->getKind() != GroupStudy)
    {
        throw ValidationException("Only study groups can be deleted");
    }
    if (group->getOwnerId() != actorId && !actor->canDeleteAnyPost())
    {
        throw PermissionException("Only the owner can delete this group");
    }
    std::string name = group->getName();
    deleteGroupNow(groupId, actorId);
    bus.publish(Event(EventGroup, actorId, 0, groupId, "deleted " + name));
}

Post* InteractionService::postToGroup(int viewerId, int groupId, const std::string& text)
{
    requireAccount(viewerId);
    Group* group = requireGroup(groupId);
    int code = group->roleOf(viewerId);
    if (code < 0 || !Role::forCode(code).canPost())
    {
        throw PermissionException("You cannot post in this group");
    }
    Post* made = publish(PostFactory::makeText(viewerId, text));
    group->addPost(made->getId());
    groups->markChanged();
    return made;
}

void InteractionService::attachReports(ReportManager* manager)
{
    reports = manager;
}

void InteractionService::reportPost(int viewerId, int postId, const std::string& reason)
{
    requireAccount(viewerId);
    if (reports == nullptr)
    {
        throw ValidationException("Reports are not available");
    }
    Post* post = visiblePost(viewerId, postId);
    if (post->getAuthorId() == viewerId)
    {
        throw ValidationException("You cannot report your own post");
    }
    reports->add(postId, viewerId, reason);
    bus.publish(Event(EventReport, viewerId, post->getAuthorId(), postId, reason));
}

void InteractionService::dismissReport(int adminId, int postId, int reporterId)
{
    Account* admin = requireAccount(adminId);
    if (!admin->canViewReports())
    {
        throw PermissionException("Only an Admin can handle reports");
    }
    if (reports == nullptr)
    {
        throw ValidationException("Reports are not available");
    }
    reports->dismiss(postId, reporterId);
}
Post* InteractionService::ownPost(int viewerId, int postId) const
{
    requireAccount(viewerId);
    Post* post = posts.findById(postId);
    if (post == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (post->getAuthorId() != viewerId)
    {
        throw PermissionException("Only the author can do that");
    }
    return post;
}

Chat* InteractionService::chatOf(int viewerId, int chatId) const
{
    requireAccount(viewerId);
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    if (!chat->includes(viewerId))
    {
        throw PermissionException("You are not part of this chat");
    }
    return chat;
}

Message* InteractionService::sharePost(int senderId, int postId, int receiverId)
{
    requireAccount(senderId);
    visiblePost(senderId, postId);
    if (senderId == receiverId)
    {
        throw ValidationException("Choose someone else to share with");
    }
    Chat* chat = openChat(senderId, receiverId);
    Message* message = chats.sendShared(chat->getId(), senderId, postId);
    bus.publish(Event(EventShare, senderId, receiverId, postId, ""));
    bus.publish(Event(EventMessage, senderId, receiverId, chat->getId(), ""));
    bots.onUserMessage(chat->getId(), senderId);
    return message;
}

void InteractionService::unsendMessage(int viewerId, int chatId, int messageId)
{
    Chat* chat = chatOf(viewerId, chatId);
    Message* message = chat->findMessage(messageId);
    if (message == nullptr)
    {
        throw ValidationException("That message no longer exists");
    }
    if (message->getSenderId() != viewerId)
    {
        throw PermissionException("You can only unsend your own messages");
    }
    int position = -1;
    Message* detached = chat->detachMessage(messageId, position);
    chats.markChanged();
    undo.schedule(new UnsendMessageAction(chats, chatId, detached, position), 5);
}

void InteractionService::reactToMessage(int viewerId, int chatId, int messageId, int code)
{
    Chat* chat = chatOf(viewerId, chatId);
    Message* message = chat->findMessage(messageId);
    if (message == nullptr)
    {
        throw ValidationException("That message no longer exists");
    }
    if (!Message::isValidReaction(code))
    {
        throw ValidationException("That reaction does not exist");
    }
    int before = message->reactionOf(viewerId);
    int after = code;
    if (before == code)
    {
        after = ReactionNone;
    }
    message->setReaction(viewerId, after);
    chats.markChanged();
    undo.schedule(new ReactAction(chats, chatId, messageId, viewerId, before, after), 5);
}

void InteractionService::archivePost(int viewerId, int postId)
{
    ownPost(viewerId, postId);
    posts.archive(postId);
}

void InteractionService::unarchivePost(int viewerId, int postId)
{
    ownPost(viewerId, postId);
    posts.unarchive(postId);
}

void InteractionService::pinPost(int viewerId, int postId)
{
    ownPost(viewerId, postId);
    posts.pin(postId);
}

void InteractionService::unpinPost(int viewerId, int postId)
{
    ownPost(viewerId, postId);
    posts.unpin(postId);
}

Post* InteractionService::saveDraft(Post* post)
{
    if (post != nullptr)
    {
        post->setDraft(true);
    }
    store(post);
    posts.touchFlags();
    return post;
}

Post* InteractionService::publishLater(Post* post, const Time& when, bool asCapsule)
{
    if (post == nullptr)
    {
        throw ValidationException("There is no post to publish");
    }
    try
    {
        post->scheduleRelease(when, asCapsule);
    }
    catch (...)
    {
        delete post;
        throw;
    }
    store(post);
    posts.noteScheduled();
    return post;
}

void InteractionService::publishNow(int viewerId, int postId)
{
    Post* post = ownPost(viewerId, postId);
    if (post->isLiveAt(Time::now()))
    {
        throw ValidationException("This post is already published");
    }
    post->markPublishedNow();
    posts.noteChanged();
    posts.noteScheduled();
    announce(post);
}

void InteractionService::releaseDuePosts()
{
    List<Post*> due;
    posts.collectDueReleases(Time::now().getSeconds(), due);
    for (int i = 0; i < due.count(); i++)
    {
        announce(due[i]);
    }
}
