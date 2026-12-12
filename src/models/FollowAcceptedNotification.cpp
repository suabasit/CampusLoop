#include "models/FollowAcceptedNotification.h"

FollowAcceptedNotification::FollowAcceptedNotification()
    : Notification()
{
}

FollowAcceptedNotification::FollowAcceptedNotification(int recipient, int actor)
    : Notification(recipient, actor)
{
}

unsigned char FollowAcceptedNotification::getTypeTag() const
{
    return NotifFollowAccepted;
}

std::string FollowAcceptedNotification::describe(const std::string& actorName) const
{
    return actorName + " accepted your follow request";
}

std::string FollowAcceptedNotification::getIconName() const
{
    return "check";
}

NotificationTarget FollowAcceptedNotification::getTargetKind() const
{
    return TargetProfile;
}