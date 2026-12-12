#pragma once
#include "models/Notification.h"

class StoryReplyNotification : public Notification
{
private:
    int storyId;

public:
    StoryReplyNotification();
    StoryReplyNotification(int recipient, int actor, int story);

    unsigned char getTypeTag() const override;
    std::string describe(const std::string& actorName) const override;
    std::string getIconName() const override;
    NotificationTarget getTargetKind() const override;
    int getTargetId() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
