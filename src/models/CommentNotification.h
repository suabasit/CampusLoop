#pragma once
#include "models/Notification.h"

class CommentNotification : public Notification
{
private:
    int postId;

public:
    CommentNotification();
    CommentNotification(int recipient, int actor, int post);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
    int getTargetId() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};