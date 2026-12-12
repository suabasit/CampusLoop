#include "models/Message.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

int Message::nextId = 1;

Message::Message()
    : id(0), chatId(0), senderId(0), createdAt(Time::now()), status(StatusSent)
{
}

Message::Message(int newChatId, int newSenderId)
    : id(0), chatId(newChatId), senderId(newSenderId), createdAt(Time::now()), status(StatusSent)
{
    if (newChatId <= 0 || newSenderId <= 0)
    {
        throw ValidationException("A message needs a chat and a sender");
    }
    id = nextId;
    nextId++;
}

Message::~Message()
{
}

int Message::peekNextId()
{
    return nextId;
}

void Message::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Message::getId() const
{
    return id;
}

int Message::getChatId() const
{
    return chatId;
}

int Message::getSenderId() const
{
    return senderId;
}

// Makes sample data look like it was made earlier.
void Message::moveBack(long long seconds)
{
    createdAt = createdAt + (-seconds);
}

const Time& Message::getCreatedAt() const
{
    return createdAt;
}

DeliveryStatus Message::getStatus() const
{
    return status;
}

std::string Message::getStatusName() const
{
    if (status == StatusSeen)
    {
        return "Seen";
    }
    if (status == StatusDelivered)
    {
        return "Delivered";
    }
    return "Sent";
}

bool Message::markDelivered()
{
    if (status == StatusSent)
    {
        status = StatusDelivered;
        return true;
    }
    return false;
}

bool Message::markSeen()
{
    if (status != StatusSeen)
    {
        status = StatusSeen;
        return true;
    }
    return false;
}

void Message::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, chatId);
    BinaryIO::writeInt(out, senderId);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    BinaryIO::writeByte(out, static_cast<unsigned char>(status));
}

void Message::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    chatId = BinaryIO::readInt(in);
    senderId = BinaryIO::readInt(in);
    createdAt = Time(BinaryIO::readLong(in));
    unsigned char code = BinaryIO::readByte(in);
    if (code == StatusSent)
    {
        status = StatusSent;
    }
    else if (code == StatusDelivered)
    {
        status = StatusDelivered;
    }
    else if (code == StatusSeen)
    {
        status = StatusSeen;
    }
    else
    {
        throw FileException("A message status in the file is damaged");
    }

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}
bool Message::isValidReaction(int code)
{
    return code == ReactionHeart || code == ReactionCheck;
}

void Message::setReaction(int userId, int code)
{
    if (userId <= 0)
    {
        throw ValidationException("That account does not exist");
    }
    if (code != ReactionNone && !isValidReaction(code))
    {
        throw ValidationException("That reaction does not exist");
    }
    int index = reactors.indexOf(userId);
    if (code == ReactionNone)
    {
        if (index != -1)
        {
            reactors.removeAt(index);
            reactions.removeAt(index);
        }
        return;
    }
    if (index == -1)
    {
        reactors.add(userId);
        reactions.add(code);
        return;
    }
    reactions[index] = code;
}

int Message::reactionOf(int userId) const
{
    int index = reactors.indexOf(userId);
    if (index == -1)
    {
        return ReactionNone;
    }
    return reactions[index];
}

int Message::reactionCount(int code) const
{
    int total = 0;
    for (int i = 0; i < reactions.count(); i++)
    {
        if (reactions[i] == code)
        {
            total++;
        }
    }
    return total;
}

int Message::reactionEntries() const
{
    return reactors.count();
}

int Message::reactorAt(int index) const
{
    return reactors[index];
}

int Message::reactionAt(int index) const
{
    return reactions[index];
}
