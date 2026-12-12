#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/List.h"
#include "models/Message.h"

class Chat : public Serializable
{
private:
    static int nextId;

    int id;
    int userA;
    int userB;
    Time createdAt;
    List<Message*> messages;

    Chat(const Chat& other) = delete;
    Chat& operator=(const Chat& other) = delete;

public:
    Chat();
    Chat(int first, int second);
    ~Chat();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getUserA() const;
    int getUserB() const;
    bool includes(int userId) const;
    int otherUser(int userId) const;

    int messageCount() const;
    Message* getMessage(int index) const;
    Message* findMessage(int messageId) const;
    void addMessage(Message* message);
    bool removeMessage(int messageId);
    Message* detachMessage(int messageId, int& position);
    void insertMessage(Message* message, int position);
    bool hasMessageFrom(int userId) const;

    std::string getSummary() const;
    Time getLastActivity() const;
    int unreadCountFor(int userId) const;
    bool markDeliveredTo(int userId);
    bool markSeenBy(int userId);

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};