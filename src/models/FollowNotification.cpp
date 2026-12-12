#include "models/FollowNotification.h"

FollowNotification::FollowNotification()
    : Notification()
{
}

FollowNotification::FollowNotification(int recipient, int actor)
    : Notification(recipient, actor)
{
}

unsigned char FollowNotification::getTypeTag() const
{
    return NotifFollow;
}

std::string FollowNotification::describe(const std::string& actorName) const
{
    return actorName + " started following you";
}

std::string FollowNotification::getIconName() const
{
    return "user";
}

NotificationTarget FollowNotification::getTargetKind() const
{
    return TargetProfile;
}