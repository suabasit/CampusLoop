#pragma once
#include "models/Notification.h"

class FollowAcceptedNotification : public Notification
{
public:
    FollowAcceptedNotification();
    FollowAcceptedNotification(int recipient, int actor);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
};