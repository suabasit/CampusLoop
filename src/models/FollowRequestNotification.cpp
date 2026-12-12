#include "models/FollowRequestNotification.h"

FollowRequestNotification::FollowRequestNotification()
    : Notification()
{
}

FollowRequestNotification::FollowRequestNotification(int recipient, int actor)
    : Notification(recipient, actor)
{
}

unsigned char FollowRequestNotification::getTypeTag() const
{
    return NotifFollowRequest;
}

std::string FollowRequestNotification::describe(const std::string& actorName) const
{
    return actorName + " requested to follow you";
}

std::string FollowRequestNotification::getIconName() const
{
    return "user";
}

NotificationTarget FollowRequestNotification::getTargetKind() const
{
    return TargetProfile;
}