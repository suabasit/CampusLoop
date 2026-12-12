#include "models/LikeNotification.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

LikeNotification::LikeNotification()
    : Notification(), postId(0)
{
}

LikeNotification::LikeNotification(int recipient, int actor, int post)
    : Notification(recipient, actor), postId(post)
{
    if (post <= 0)
    {
        throw ValidationException("A like notification needs a post");
    }
}

unsigned char LikeNotification::getTypeTag() const
{
    return NotifLike;
}

std::string LikeNotification::describe(const std::string& actorName) const
{
    return actorName + " liked your post";
}

std::string LikeNotification::getIconName() const
{
    return "heart";
}

NotificationTarget LikeNotification::getTargetKind() const
{
    return TargetPost;
}

int LikeNotification::getTargetId() const
{
    return postId;
}

void LikeNotification::write(std::ostream& out) const
{
    Notification::write(out);
    BinaryIO::writeInt(out, postId);
}

void LikeNotification::read(std::istream& in)
{
    Notification::read(in);
    postId = BinaryIO::readInt(in);
}