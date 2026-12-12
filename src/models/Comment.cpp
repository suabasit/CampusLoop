#include "models/Comment.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Comment::nextId = 1;

Comment::Comment()
    : id(0), postId(0), authorId(0), text(""), createdAt(Time::now())
{
}

Comment::Comment(int newPostId, int newAuthorId, const std::string& newText)
    : id(0), postId(newPostId), authorId(newAuthorId), text(""), createdAt(Time::now())
{
    if (newPostId <= 0 || newAuthorId <= 0)
    {
        throw ValidationException("A comment needs a post and an author");
    }
    setText(newText);
    id = nextId;
    nextId++;
}

Comment::~Comment()
{
    for (int i = 0; i < replies.count(); i++)
    {
        delete replies[i];
    }
}

int Comment::peekNextId()
{
    return nextId;
}

void Comment::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Comment::getId() const
{
    return id;
}

int Comment::getPostId() const
{
    return postId;
}

int Comment::getAuthorId() const
{
    return authorId;
}

const std::string& Comment::getText() const
{
    return text;
}

// Makes sample data look like it was made earlier.
void Comment::moveBack(long long seconds)
{
    createdAt = createdAt + (-seconds);
}

const Time& Comment::getCreatedAt() const
{
    return createdAt;
}

void Comment::setText(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A comment cannot be empty");
    }
    if (value.length() > 300)
    {
        throw ValidationException("A comment must be at most 300 characters");
    }
    text = value;
}

Comment* Comment::addReply(int replyAuthorId, const std::string& replyText)
{
    Comment* reply = new Comment(postId, replyAuthorId, replyText);
    replies.add(reply);
    return reply;
}

int Comment::replyCount() const
{
    return replies.count();
}

Comment* Comment::getReply(int index) const
{
    return replies[index];
}

Comment* Comment::findById(int commentId)
{
    if (id == commentId)
    {
        return this;
    }
    for (int i = 0; i < replies.count(); i++)
    {
        Comment* found = replies[i]->findById(commentId);
        if (found != nullptr)
        {
            return found;
        }
    }
    return nullptr;
}

bool Comment::removeReply(int commentId)
{
    for (int i = 0; i < replies.count(); i++)
    {
        if (replies[i]->getId() == commentId)
        {
            delete replies[i];
            replies.removeAt(i);
            return true;
        }
    }
    for (int i = 0; i < replies.count(); i++)
    {
        if (replies[i]->removeReply(commentId))
        {
            return true;
        }
    }
    return false;
}

int Comment::totalCount() const
{
    int total = 1;
    for (int i = 0; i < replies.count(); i++)
    {
        total = total + replies[i]->totalCount();
    }
    return total;
}

void Comment::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, postId);
    BinaryIO::writeInt(out, authorId);
    BinaryIO::writeString(out, text);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    writeLikes(out);
    BinaryIO::writeInt(out, replies.count());
    for (int i = 0; i < replies.count(); i++)
    {
        replies[i]->write(out);
    }
}

void Comment::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    postId = BinaryIO::readInt(in);
    authorId = BinaryIO::readInt(in);
    setText(BinaryIO::readString(in));
    createdAt = Time(BinaryIO::readLong(in));
    readLikes(in);

    int total = BinaryIO::readInt(in);
    if (total < 0 || total > 100000)
    {
        throw FileException("The reply count of a comment is damaged");
    }
    for (int i = 0; i < total; i++)
    {
        Comment* reply = new Comment();
        try
        {
            reply->read(in);
        }
        catch (...)
        {
            delete reply;
            throw;
        }
        replies.add(reply);
    }

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}

void Comment::removeTraces(int userId)
{
    removeLikesBy(userId);
    for (int i = replies.count() - 1; i >= 0; i--)
    {
        if (replies[i]->getAuthorId() == userId)
        {
            delete replies[i];
            replies.removeAt(i);
        }
        else
        {
            replies[i]->removeTraces(userId);
        }
    }
}
