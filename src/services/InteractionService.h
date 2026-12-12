#pragma once
#include <string>
#include "core/EventBus.h"
#include "core/StudentId.h"
#include "models/Student.h"
#include "models/Post.h"
#include "models/Comment.h"
#include "models/Chat.h"
#include "models/Follow.h"
#include "models/Group.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ChatManager.h"
#include "services/NotificationManager.h"
#include "services/RelationManager.h"
#include "services/GroupManager.h"
#include "services/ImageStore.h"
#include "services/UndoManager.h"
#include "services/BotService.h"
#include "services/VisibilityService.h"
#include "services/ReportManager.h"
#include "services/StoryManager.h"

class InteractionService
{
private:
    UserManager& users;
    PostManager& posts;
    ChatManager& chats;
    NotificationManager& notes;
    RelationManager& relations;
    ImageStore& images;
    EventBus& bus;
    UndoManager& undo;
    BotService& bots;
    VisibilityService rules;
    GroupManager* groups;
    ReportManager* reports;
    StoryManager* stories;

    InteractionService(const InteractionService& other) = delete;
    InteractionService& operator=(const InteractionService& other) = delete;

    Account* requireAccount(int id) const;
    Group* requireGroup(int groupId) const;
    Collection* requireOwnCollection(int viewerId, int collectionId) const;
    Post* visiblePost(int viewerId, int postId) const;
    Post* ownPost(int viewerId, int postId) const;
    void store(Post* post);
    void announce(Post* post);
    Chat* chatOf(int viewerId, int chatId) const;
    void eraseNow(int postId, int actorId);
    void deleteGroupNow(int groupId, int actorId);
    void removeGroupsOf(int accountId);
    StoryManager& requireStories() const;
    Story* visibleStory(int viewerId, int storyId) const;
    Highlight* ownHighlight(int ownerId, int highlightId) const;
    void checkOwnStories(int ownerId, const List<int>& storyIds) const;

public:
    InteractionService(UserManager& userManager, PostManager& postManager, ChatManager& chatManager, NotificationManager& notificationManager, RelationManager& relationManager, ImageStore& imageStore, EventBus& eventBus, UndoManager& undoManager, BotService& botService);

    void attachGroups(GroupManager* manager);
    void attachStories(StoryManager* manager);

    Story* postStory(int authorId, const std::string& imageName, const std::string& caption);
    void viewStory(int viewerId, int storyId);
    Message* replyToStory(int senderId, int storyId, const std::string& text);
    Highlight* createHighlight(int ownerId, const std::string& name, const List<int>& storyIds);
    void updateHighlight(int ownerId, int highlightId, const std::string& name, const List<int>& storyIds);
    void deleteHighlight(int ownerId, int highlightId);

    Student* signUpStudent(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& studentId);
    Account* login(const std::string& username, const std::string& password);
    void logout(int userId);

    Post* publish(Post* post);
    Post* saveDraft(Post* post);
    Post* publishLater(Post* post, const Time& when, bool asCapsule);
    void publishNow(int viewerId, int postId);
    void releaseDuePosts();
    bool canDelete(int viewerId, const Post& post) const;
    void deletePost(int requesterId, int postId);
    void deleteAccount(int requesterId, int accountId);

    bool togglePostLike(int viewerId, int postId);
    bool toggleCommentLike(int viewerId, int commentId);
    Comment* addComment(int viewerId, int postId, const std::string& text);
    Comment* addReply(int viewerId, int commentId, const std::string& text);
    void deleteComment(int viewerId, int commentId);
    void votePoll(int viewerId, int postId, int optionIndex);
    void claimItem(int viewerId, int postId);
    void respondEvent(int viewerId, int postId, int answer);

    bool toggleSave(int viewerId, int postId);
    void toggleInCollection(int viewerId, int postId, int collectionId);
    Collection* createCollection(int viewerId, const std::string& name, int firstPostId);
    void deleteCollection(int viewerId, int collectionId);
    void editCaption(int viewerId, int postId, const std::string& text);

    void markNotificationRead(int viewerId, int notificationId);
    void markAllNotificationsRead(int viewerId);
    void clearNotifications(int viewerId);
    void markChatSeen(int viewerId, int chatId);

    FollowStatus follow(int viewerId, int targetId);
    void unfollow(int viewerId, int targetId);
    void acceptRequest(int ownerId, int requesterId);
    void declineRequest(int ownerId, int requesterId);

    void block(int ownerId, int targetId);
    void unblock(int ownerId, int targetId);
    void mute(int ownerId, int targetId);
    void unmute(int ownerId, int targetId);
    void restrict(int ownerId, int targetId);
    void unrestrict(int ownerId, int targetId);

    void attachReports(ReportManager* manager);
    void reportPost(int viewerId, int postId, const std::string& reason);
    void dismissReport(int adminId, int postId, int reporterId);

    Chat* openChat(int viewerId, int otherId);
    Message* sendText(int senderId, int chatId, const std::string& text);
    Message* sendPhoto(int senderId, int chatId, const std::string& imageName);
    Message* sharePost(int senderId, int postId, int receiverId);
    void unsendMessage(int viewerId, int chatId, int messageId);
    void reactToMessage(int viewerId, int chatId, int messageId, int code);

    void archivePost(int viewerId, int postId);
    void unarchivePost(int viewerId, int postId);
    void pinPost(int viewerId, int postId);
    void unpinPost(int viewerId, int postId);

    Group* createStudyGroup(int viewerId, const std::string& name, const std::string& about);
    void joinSociety(int viewerId, int societyId);
    void leaveGroup(int viewerId, int groupId);
    void addGroupMember(int actorId, int groupId, const std::string& username);
    void removeGroupMember(int actorId, int groupId, int userId);
    void setGroupRole(int actorId, int groupId, int userId, int roleCode);
    void deleteGroup(int actorId, int groupId);
    Post* postToGroup(int viewerId, int groupId, const std::string& text);

    void autoSave();
    void saveAllIfChanged();
};