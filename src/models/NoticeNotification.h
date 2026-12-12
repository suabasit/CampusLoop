#pragma once
#include "models/Notification.h"

class NoticeNotification : public Notification
{
private:
    int postId;

public:
    NoticeNotification();
    NoticeNotification(int recipient, int actor, int post);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
    int getTargetId() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};