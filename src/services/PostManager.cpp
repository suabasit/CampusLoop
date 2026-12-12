#include "services/PostManager.h"
#include "services/FileManager.h"
#include "models/PostFactory.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char commentTag = 1;
    const unsigned char flagsTag = 100;
    const int pinLimit = 3;
}

PostManager::PostManager()
    : flagChanges(0), lastReleaseCheck(0), nextRelease(0), changed(false)
{
}

PostManager::~PostManager()
{
    clearAll();
}

void PostManager::clearAll()
{
    for (int i = 0; i < posts.count(); i++)
    {
        delete posts[i];
    }
    posts.clear();

    for (int i = 0; i < comments.count(); i++)
    {
        delete comments[i];
    }
    comments.clear();

    tagNames.clear();
    tagPostIds.clear();
    flags.clear();
}

void PostManager::rebuildTags()
{
    tagNames.clear();
    tagPostIds.clear();
    for (int i = 0; i < posts.count(); i++)
    {
        List<std::string> tags;
        posts[i]->getTags(tags);
        for (int j = 0; j < tags.count(); j++)
        {
            int index = tagNames.indexOf(tags[j]);
            if (index == -1)
            {
                tagNames.add(tags[j]);
                List<int> ids;
                ids.add(posts[i]->getId());
                tagPostIds.add(ids);
            }
            else
            {
                tagPostIds[index].add(posts[i]->getId());
            }
        }
    }
}

void PostManager::load()
{
    clearAll();
    if (FileManager::exists("posts.dat"))
    {
        loadPosts();
    }
    if (FileManager::exists("comments.dat"))
    {
        loadComments();
    }
    applyStates();
    lastReleaseCheck = Time::now().getSeconds();
    recomputeNextRelease();
    rebuildTags();
    changed = false;
}

void PostManager::loadPosts()
{
    std::string bytes = FileManager::readData("posts.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open posts.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("posts.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag == flagsTag)
        {
            std::istringstream stream(block, std::ios::binary);
            flags.read(stream);
            continue;
        }
        Post* post = PostFactory::createEmpty(tag);
        try
        {
            std::istringstream stream(block, std::ios::binary);
            post->read(stream);
        }
        catch (...)
        {
            delete post;
            throw;
        }
        posts.add(post);
    }
}

void PostManager::loadComments()
{
    std::string bytes = FileManager::readData("comments.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open comments.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("comments.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag != commentTag)
        {
            throw FileException("comments.dat contains an unknown record");
        }
        Comment* comment = new Comment();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            comment->read(stream);
        }
        catch (...)
        {
            delete comment;
            throw;
        }
        comments.add(comment);
    }
}

void PostManager::save()
{
    FileManager::ensureDataFolder();
    savePosts();
    saveComments();
    saveTags();
    changed = false;
}

void PostManager::savePosts() const
{
    std::ofstream out(FileManager::tempPath("posts.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open posts.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, posts.count() + 1);
    for (int i = 0; i < posts.count(); i++)
    {
        BinaryIO::writeRecord(out, posts[i]->getTypeTag(), *posts[i]);
    }
    PostFlags snapshot = flags;
    snapshot.clearStates();
    for (int i = 0; i < posts.count(); i++)
    {
        if (posts[i]->isDraft())
        {
            snapshot.addDraft(posts[i]->getId());
        }
        if (posts[i]->hasRelease())
        {
            snapshot.addRelease(posts[i]->getId(), posts[i]->getReleaseTime().getSeconds(), posts[i]->isCapsule());
        }
    }
    BinaryIO::writeRecord(out, flagsTag, snapshot);
    out.close();
    FileManager::commit("posts.dat");
}

void PostManager::saveComments() const
{
    std::ofstream out(FileManager::tempPath("comments.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open comments.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, comments.count());
    for (int i = 0; i < comments.count(); i++)
    {
        BinaryIO::writeRecord(out, commentTag, *comments[i]);
    }
    out.close();
    FileManager::commit("comments.dat");
}

void PostManager::saveTags() const
{
    std::ofstream out(FileManager::tempPath("tags.txt"));
    if (!out)
    {
        throw FileException("Could not open tags.txt for saving");
    }
    for (int i = 0; i < tagNames.count(); i++)
    {
        out << tagNames[i];
        for (int j = 0; j < tagPostIds[i].count(); j++)
        {
            out << " " << tagPostIds[i][j];
        }
        out << "\n";
    }
    out.close();
    FileManager::commit("tags.txt");
}

void PostManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void PostManager::markChanged()
{
    changed = true;
}

void PostManager::noteChanged()
{
    changed = true;
    rebuildTags();
}

int PostManager::count() const
{
    return posts.count();
}

Post* PostManager::at(int index) const
{
    return posts[index];
}

Post* PostManager::findById(int id) const
{
    for (int i = 0; i < posts.count(); i++)
    {
        if (posts[i]->getId() == id)
        {
            return posts[i];
        }
    }
    return nullptr;
}

void PostManager::addPost(Post* post)
{
    if (post == nullptr)
    {
        throw ValidationException("There is no post to add");
    }
    if (findById(post->getId()) != nullptr)
    {
        throw ValidationException("This post is already stored");
    }
    posts.add(post);
    noteChanged();
    recomputeNextRelease();
}

Post* PostManager::detachPost(int id)
{
    for (int i = 0; i < posts.count(); i++)
    {
        if (posts[i]->getId() == id)
        {
            Post* post = posts[i];
            posts.removeAt(i);
            noteChanged();
            return post;
        }
    }
    return nullptr;
}

void PostManager::reattachPost(Post* post)
{
    addPost(post);
}

bool PostManager::removePost(int id)
{
    Post* post = detachPost(id);
    if (post == nullptr)
    {
        return false;
    }
    deleteCommentsOf(id);
    delete post;
    return true;
}

void PostManager::deleteCommentsOf(int postId)
{
    for (int i = comments.count() - 1; i >= 0; i--)
    {
        if (comments[i]->getPostId() == postId)
        {
            delete comments[i];
            comments.removeAt(i);
            changed = true;
        }
    }
}

void PostManager::collectByAuthor(int authorId, List<Post*>& result) const
{
    for (int i = 0; i < posts.count(); i++)
    {
        if (posts[i]->getAuthorId() == authorId)
        {
            result.add(posts[i]);
        }
    }
}

void PostManager::collectByTag(const std::string& tag, List<Post*>& result) const
{
    int index = tagNames.indexOf(TextParser::toLower(tag));
    if (index == -1)
    {
        return;
    }
    for (int i = 0; i < tagPostIds[index].count(); i++)
    {
        Post* post = findById(tagPostIds[index][i]);
        if (post != nullptr)
        {
            result.add(post);
        }
    }
}

Comment* PostManager::addComment(int postId, int authorId, const std::string& text)
{
    if (findById(postId) == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    Comment* comment = new Comment(postId, authorId, text);
    comments.add(comment);
    changed = true;
    return comment;
}

Comment* PostManager::addReply(int parentCommentId, int authorId, const std::string& text)
{
    Comment* parent = findComment(parentCommentId);
    if (parent == nullptr)
    {
        throw ValidationException("That comment no longer exists");
    }
    Comment* reply = parent->addReply(authorId, text);
    changed = true;
    return reply;
}

Comment* PostManager::findComment(int commentId) const
{
    for (int i = 0; i < comments.count(); i++)
    {
        Comment* found = comments[i]->findById(commentId);
        if (found != nullptr)
        {
            return found;
        }
    }
    return nullptr;
}

bool PostManager::removeComment(int commentId)
{
    for (int i = 0; i < comments.count(); i++)
    {
        if (comments[i]->getId() == commentId)
        {
            delete comments[i];
            comments.removeAt(i);
            changed = true;
            return true;
        }
    }
    for (int i = 0; i < comments.count(); i++)
    {
        if (comments[i]->removeReply(commentId))
        {
            changed = true;
            return true;
        }
    }
    return false;
}

void PostManager::collectComments(int postId, List<Comment*>& result) const
{
    for (int i = 0; i < comments.count(); i++)
    {
        if (comments[i]->getPostId() == postId)
        {
            result.add(comments[i]);
        }
    }
}

int PostManager::commentCountOf(int postId) const
{
    int total = 0;
    for (int i = 0; i < comments.count(); i++)
    {
        if (comments[i]->getPostId() == postId)
        {
            total = total + comments[i]->totalCount();
        }
    }
    return total;
}

void PostManager::detachCommentsOf(int postId, List<Comment*>& result)
{
    for (int i = comments.count() - 1; i >= 0; i--)
    {
        if (comments[i]->getPostId() == postId)
        {
            result.add(comments[i]);
            comments.removeAt(i);
            changed = true;
        }
    }
}

void PostManager::reattachComment(Comment* comment)
{
    if (comment == nullptr)
    {
        return;
    }
    comments.add(comment);
    changed = true;
}

void PostManager::removeTracesOf(int userId)
{
    for (int i = 0; i < posts.count(); i++)
    {
        posts[i]->removeTraces(userId);
    }
    for (int i = comments.count() - 1; i >= 0; i--)
    {
        if (comments[i]->getAuthorId() == userId)
        {
            delete comments[i];
            comments.removeAt(i);
        }
        else
        {
            comments[i]->removeTraces(userId);
        }
    }
    changed = true;
}

int PostManager::tagCount() const
{
    return tagNames.count();
}

const std::string& PostManager::tagNameAt(int index) const
{
    return tagNames[index];
}

int PostManager::tagUseCount(int index) const
{
    return tagPostIds[index].count();
}
int PostManager::getPinLimit()
{
    return pinLimit;
}

bool PostManager::isArchived(int postId) const
{
    return flags.isArchived(postId);
}

bool PostManager::isPinned(int postId) const
{
    return flags.isPinned(postId);
}

int PostManager::pinnedCountOf(int authorId) const
{
    int total = 0;
    for (int i = 0; i < posts.count(); i++)
    {
        if (posts[i]->getAuthorId() == authorId && flags.isPinned(posts[i]->getId()))
        {
            total++;
        }
    }
    return total;
}

void PostManager::archive(int postId)
{
    if (findById(postId) == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (flags.isArchived(postId))
    {
        throw ValidationException("This post is already archived");
    }
    flags.setArchived(postId, true);
    changed = true;
    flagChanges++;
}

void PostManager::unarchive(int postId)
{
    if (!flags.isArchived(postId))
    {
        throw ValidationException("This post is not archived");
    }
    flags.setArchived(postId, false);
    changed = true;
    flagChanges++;
}

void PostManager::pin(int postId)
{
    Post* post = findById(postId);
    if (post == nullptr)
    {
        throw ValidationException("That post no longer exists");
    }
    if (flags.isArchived(postId))
    {
        throw ValidationException("Unarchive the post before pinning it");
    }
    if (flags.isPinned(postId))
    {
        throw ValidationException("This post is already pinned");
    }
    if (pinnedCountOf(post->getAuthorId()) >= pinLimit)
    {
        throw ValidationException("You can pin at most 3 posts");
    }
    flags.setPinned(postId, true);
    changed = true;
    flagChanges++;
}

void PostManager::unpin(int postId)
{
    if (!flags.isPinned(postId))
    {
        throw ValidationException("This post is not pinned");
    }
    flags.setPinned(postId, false);
    changed = true;
    flagChanges++;
}

int PostManager::flagStamp() const
{
    return flagChanges;
}

void PostManager::applyStates()
{
    for (int i = 0; i < flags.draftCount(); i++)
    {
        Post* post = findById(flags.draftAt(i));
        if (post != nullptr)
        {
            post->setDraft(true);
        }
    }
    for (int i = 0; i < flags.releaseCount(); i++)
    {
        Post* post = findById(flags.releaseIdAt(i));
        if (post != nullptr)
        {
            post->restoreRelease(flags.releaseTimeAt(i), flags.releaseIsCapsule(i));
        }
    }
}

void PostManager::recomputeNextRelease()
{
    nextRelease = 0;
    for (int i = 0; i < posts.count(); i++)
    {
        Post* post = posts[i];
        if (post->isDraft() || !post->hasRelease())
        {
            continue;
        }
        long long when = post->getReleaseTime().getSeconds();
        if (when <= lastReleaseCheck)
        {
            continue;
        }
        if (nextRelease == 0 || when < nextRelease)
        {
            nextRelease = when;
        }
    }
}

void PostManager::touchFlags()
{
    flagChanges++;
    changed = true;
}

void PostManager::noteScheduled()
{
    recomputeNextRelease();
    touchFlags();
}

void PostManager::collectDueReleases(long long now, List<Post*>& result)
{
    if (nextRelease == 0 || now < nextRelease)
    {
        return;
    }
    for (int i = 0; i < posts.count(); i++)
    {
        Post* post = posts[i];
        if (post->isDraft() || !post->hasRelease())
        {
            continue;
        }
        long long when = post->getReleaseTime().getSeconds();
        if (when > lastReleaseCheck && when <= now)
        {
            result.add(post);
            if (post->isCapsule())
            {
                freshCapsules.add(post->getId());
            }
        }
    }
    lastReleaseCheck = now;
    recomputeNextRelease();
    flagChanges++;
}

bool PostManager::takeFreshCapsule(int postId)
{
    return freshCapsules.removeItem(postId);
}
