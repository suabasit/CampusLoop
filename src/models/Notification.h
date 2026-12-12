#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"

enum NotificationType
{
    NotifLike = 1,
    NotifComment = 2,
    NotifFollow = 3,
    NotifFollowRequest = 4,
    NotifNotice = 5,
    NotifFollowAccepted = 6,
    NotifStoryReply = 7
};

enum NotificationTarget
{
    TargetNone = 0,
    TargetPost = 1,
    TargetProfile = 2,
    TargetChat = 3
};

class Notification : public Serializable
{
private:
    static int nextId;

    int id;
    int recipientId;
    int actorId;
    Time createdAt;
    bool seen;

protected:
    Notification();
    Notification(int recipient, int actor);

public:
    virtual ~Notification();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getRecipientId() const;
    int getActorId() const;
    const Time& getCreatedAt() const;
    bool isRead() const;
    void markRead();

    virtual unsigned char getTypeTag() const = 0;
    virtual std::string describe(const std::string& actorName) const = 0;
    virtual std::string getIconName() const = 0;
    virtual NotificationTarget getTargetKind() const = 0;
    virtual int getTargetId() const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};