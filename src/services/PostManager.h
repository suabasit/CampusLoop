#pragma once
#include <string>
#include "core/List.h"
#include "models/Post.h"
#include "models/Comment.h"
#include "models/PostFlags.h"

class PostManager
{
private:
    List<Post*> posts;
    List<Comment*> comments;
    List<std::string> tagNames;
    List<List<int> > tagPostIds;
    PostFlags flags;
    int flagChanges;
    long long lastReleaseCheck;
    long long nextRelease;
    List<int> freshCapsules;

    void applyStates();
    void recomputeNextRelease();
    bool changed;

    PostManager(const PostManager& other) = delete;
    PostManager& operator=(const PostManager& other) = delete;

    void clearAll();
    void rebuildTags();
    void loadPosts();
    void loadComments();
    void savePosts() const;
    void saveComments() const;
    void saveTags() const;

public:
    PostManager();
    ~PostManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();
    void noteChanged();

    int count() const;
    Post* at(int index) const;
    Post* findById(int id) const;

    void addPost(Post* post);
    Post* detachPost(int id);
    void reattachPost(Post* post);
    bool removePost(int id);
    void deleteCommentsOf(int postId);

    void detachCommentsOf(int postId, List<Comment*>& result);
    void reattachComment(Comment* comment);
    void removeTracesOf(int userId);

    void collectByAuthor(int authorId, List<Post*>& result) const;
    void collectByTag(const std::string& tag, List<Post*>& result) const;

    Comment* addComment(int postId, int authorId, const std::string& text);
    Comment* addReply(int parentCommentId, int authorId, const std::string& text);
    Comment* findComment(int commentId) const;
    bool removeComment(int commentId);
    void collectComments(int postId, List<Comment*>& result) const;
    int commentCountOf(int postId) const;

    static int getPinLimit();
    int flagStamp() const;
    void touchFlags();
    void noteScheduled();
    void collectDueReleases(long long now, List<Post*>& result);
    bool takeFreshCapsule(int postId);
    bool isArchived(int postId) const;
    bool isPinned(int postId) const;
    int pinnedCountOf(int authorId) const;
    void archive(int postId);
    void unarchive(int postId);
    void pin(int postId);
    void unpin(int postId);

    int tagCount() const;
    const std::string& tagNameAt(int index) const;
    int tagUseCount(int index) const;
};
