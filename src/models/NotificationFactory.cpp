#include "models/NotificationFactory.h"
#include "models/LikeNotification.h"
#include "models/CommentNotification.h"
#include "models/FollowNotification.h"
#include "models/FollowRequestNotification.h"
#include "models/FollowAcceptedNotification.h"
#include "models/NoticeNotification.h"
#include "models/StoryReplyNotification.h"
#include "core/Exceptions.h"

Notification* NotificationFactory::createEmpty(unsigned char typeTag)
{
    if (typeTag == NotifLike)
    {
        return new LikeNotification();
    }
    if (typeTag == NotifComment)
    {
        return new CommentNotification();
    }
    if (typeTag == NotifFollow)
    {
        return new FollowNotification();
    }
    if (typeTag == NotifFollowRequest)
    {
        return new FollowRequestNotification();
    }
    if (typeTag == NotifFollowAccepted)
    {
        return new FollowAcceptedNotification();
    }
    if (typeTag == NotifNotice)
    {
        return new NoticeNotification();
    }
    if (typeTag == NotifStoryReply)
    {
        return new StoryReplyNotification();
    }
    throw FileException("Unknown notification type in file");
}

Notification* NotificationFactory::fromEvent(const Event& event)
{
    int recipient = event.getTargetUserId();
    int actor = event.getActorId();
    if (recipient <= 0 || actor <= 0 || recipient == actor)
    {
        return nullptr;
    }

    EventKind kind = event.getKind();
    if (kind == EventLike)
    {
        return new LikeNotification(recipient, actor, event.getTargetId());
    }
    if (kind == EventComment)
    {
        return new CommentNotification(recipient, actor, event.getTargetId());
    }
    if (kind == EventFollow)
    {
        return new FollowNotification(recipient, actor);
    }
    if (kind == EventFollowRequest)
    {
        return new FollowRequestNotification(recipient, actor);
    }
    if (kind == EventFollowAccepted)
    {
        return new FollowAcceptedNotification(recipient, actor);
    }
    if (kind == EventNotice)
    {
        return new NoticeNotification(recipient, actor, event.getTargetId());
    }
    if (kind == EventStoryReply)
    {
        return new StoryReplyNotification(recipient, actor, event.getTargetId());
    }
    return nullptr;
}