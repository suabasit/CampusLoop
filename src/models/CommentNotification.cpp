#include "models/CommentNotification.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

CommentNotification::CommentNotification()
    : Notification(), postId(0)
{
}

CommentNotification::CommentNotification(int recipient, int actor, int post)
    : Notification(recipient, actor), postId(post)
{
    if (post <= 0)
    {
        throw ValidationException("A comment notification needs a post");
    }
}

unsigned char CommentNotification::getTypeTag() const
{
    return NotifComment;
}

std::string CommentNotification::describe(const std::string& actorName) const
{
    return actorName + " commented on your post";
}

std::string CommentNotification::getIconName() const
{
    return "comment";
}

NotificationTarget CommentNotification::getTargetKind() const
{
    return TargetPost;
}

int CommentNotification::getTargetId() const
{
    return postId;
}

void CommentNotification::write(std::ostream& out) const
{
    Notification::write(out);
    BinaryIO::writeInt(out, postId);
}

void CommentNotification::read(std::istream& in)
{
    Notification::read(in);
    postId = BinaryIO::readInt(in);
}