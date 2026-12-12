#pragma once
#include "models/Notification.h"

class FollowNotification : public Notification
{
public:
    FollowNotification();
    FollowNotification(int recipient, int actor);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
};