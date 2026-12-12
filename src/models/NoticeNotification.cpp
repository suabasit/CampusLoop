#include "models/NoticeNotification.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

NoticeNotification::NoticeNotification()
    : Notification(), postId(0)
{
}

NoticeNotification::NoticeNotification(int recipient, int actor, int post)
    : Notification(recipient, actor), postId(post)
{
    if (post <= 0)
    {
        throw ValidationException("A notice notification needs a post");
    }
}

unsigned char NoticeNotification::getTypeTag() const
{
    return NotifNotice;
}

std::string NoticeNotification::describe(const std::string& actorName) const
{
    return actorName + " posted a notice";
}

std::string NoticeNotification::getIconName() const
{
    return "megaphone";
}

NotificationTarget NoticeNotification::getTargetKind() const
{
    return TargetPost;
}

int NoticeNotification::getTargetId() const
{
    return postId;
}

void NoticeNotification::write(std::ostream& out) const
{
    Notification::write(out);
    BinaryIO::writeInt(out, postId);
}

void NoticeNotification::read(std::istream& in)
{
    Notification::read(in);
    postId = BinaryIO::readInt(in);
}