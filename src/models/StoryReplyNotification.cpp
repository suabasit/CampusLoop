#include "models/StoryReplyNotification.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

StoryReplyNotification::StoryReplyNotification()
    : Notification(), storyId(0)
{
}

StoryReplyNotification::StoryReplyNotification(int recipient, int actor, int story)
    : Notification(recipient, actor), storyId(story)
{
    if (story <= 0)
    {
        throw ValidationException("A story reply notification needs a story");
    }
}

unsigned char StoryReplyNotification::getTypeTag() const
{
    return NotifStoryReply;
}

std::string StoryReplyNotification::describe(const std::string& actorName) const
{
    return actorName + " replied to your story";
}

std::string StoryReplyNotification::getIconName() const
{
    return "story";
}

NotificationTarget StoryReplyNotification::getTargetKind() const
{
    return TargetChat;
}

int StoryReplyNotification::getTargetId() const
{
    return storyId;
}

void StoryReplyNotification::write(std::ostream& out) const
{
    Notification::write(out);
    BinaryIO::writeInt(out, storyId);
}

void StoryReplyNotification::read(std::istream& in)
{
    Notification::read(in);
    storyId = BinaryIO::readInt(in);
}
