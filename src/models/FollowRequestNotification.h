#pragma once
#include "models/Notification.h"

class FollowRequestNotification : public Notification
{
public:
    FollowRequestNotification();
    FollowRequestNotification(int recipient, int actor);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
};