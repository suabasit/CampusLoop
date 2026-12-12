#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/List.h"

enum MessageType
{
    MessageTypeText = 1,
    MessageTypePhoto = 2,
    MessageTypeSharedPost = 3,
    MessageTypeStoryReply = 4
};

enum ReactionCode
{
    ReactionNone = 0,
    ReactionHeart = 1,
    ReactionCheck = 2
};

enum DeliveryStatus
{
    StatusSent = 0,
    StatusDelivered = 1,
    StatusSeen = 2
};

class Message : public Serializable
{
private:
    static int nextId;

    int id;
    int chatId;
    int senderId;
    Time createdAt;
    DeliveryStatus status;
    List<int> reactors;
    List<int> reactions;

protected:
    Message();
    Message(int newChatId, int newSenderId);

public:
    virtual ~Message();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getChatId() const;
    int getSenderId() const;
    const Time& getCreatedAt() const;
    void moveBack(long long seconds);
    DeliveryStatus getStatus() const;
    std::string getStatusName() const;

    bool markDelivered();
    bool markSeen();

    static bool isValidReaction(int code);
    void setReaction(int userId, int code);
    int reactionOf(int userId) const;
    int reactionCount(int code) const;
    int reactionEntries() const;
    int reactorAt(int index) const;
    int reactionAt(int index) const;

    virtual unsigned char getTypeTag() const = 0;
    virtual std::string getPreview() const = 0;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
