#include "models/Chat.h"
#include "models/MessageFactory.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <sstream>

int Chat::nextId = 1;

Chat::Chat()
    : id(0), userA(0), userB(0), createdAt(Time::now())
{
}

Chat::Chat(int first, int second)
    : id(0), userA(first), userB(second), createdAt(Time::now())
{
    if (first <= 0 || second <= 0)
    {
        throw ValidationException("A chat needs two accounts");
    }
    if (first == second)
    {
        throw ValidationException("You cannot chat with yourself");
    }
    if (first > second)
    {
        userA = second;
        userB = first;
    }
    id = nextId;
    nextId++;
}

Chat::~Chat()
{
    for (int i = 0; i < messages.count(); i++)
    {
        delete messages[i];
    }
}

int Chat::peekNextId()
{
    return nextId;
}

void Chat::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Chat::getId() const
{
    return id;
}

int Chat::getUserA() const
{
    return userA;
}

int Chat::getUserB() const
{
    return userB;
}

bool Chat::includes(int userId) const
{
    return userId == userA || userId == userB;
}

int Chat::otherUser(int userId) const
{
    if (userId == userA)
    {
        return userB;
    }
    return userA;
}

int Chat::messageCount() const
{
    return messages.count();
}

Message* Chat::getMessage(int index) const
{
    return messages[index];
}

Message* Chat::findMessage(int messageId) const
{
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getId() == messageId)
        {
            return messages[i];
        }
    }
    return nullptr;
}

void Chat::addMessage(Message* message)
{
    if (message == nullptr)
    {
        throw ValidationException("There is no message to add");
    }
    if (message->getChatId() != id)
    {
        throw ValidationException("This message belongs to another chat");
    }
    if (!includes(message->getSenderId()))
    {
        throw PermissionException("That user is not part of this chat");
    }
    messages.add(message);
}

bool Chat::removeMessage(int messageId)
{
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getId() == messageId)
        {
            delete messages[i];
            messages.removeAt(i);
            return true;
        }
    }
    return false;
}

Message* Chat::detachMessage(int messageId, int& position)
{
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getId() == messageId)
        {
            Message* message = messages[i];
            messages.removeAt(i);
            position = i;
            return message;
        }
    }
    position = -1;
    return nullptr;
}

void Chat::insertMessage(Message* message, int position)
{
    if (message == nullptr)
    {
        return;
    }
    if (position < 0 || position > messages.count())
    {
        position = messages.count();
    }
    messages.insertAt(position, message);
}

bool Chat::hasMessageFrom(int userId) const
{
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getSenderId() == userId)
        {
            return true;
        }
    }
    return false;
}

std::string Chat::getSummary() const
{
    if (messages.isEmpty())
    {
        return "No messages yet";
    }
    return messages[messages.count() - 1]->getPreview();
}

Time Chat::getLastActivity() const
{
    if (messages.isEmpty())
    {
        return createdAt;
    }
    return messages[messages.count() - 1]->getCreatedAt();
}

int Chat::unreadCountFor(int userId) const
{
    int total = 0;
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getSenderId() != userId && messages[i]->getStatus() != StatusSeen)
        {
            total++;
        }
    }
    return total;
}

bool Chat::markDeliveredTo(int userId)
{
    bool anyChange = false;
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getSenderId() != userId)
        {
            if (messages[i]->markDelivered())
            {
                anyChange = true;
            }
        }
    }
    return anyChange;
}

bool Chat::markSeenBy(int userId)
{
    bool anyChange = false;
    for (int i = 0; i < messages.count(); i++)
    {
        if (messages[i]->getSenderId() != userId)
        {
            if (messages[i]->markSeen())
            {
                anyChange = true;
            }
        }
    }
    return anyChange;
}

void Chat::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, userA);
    BinaryIO::writeInt(out, userB);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    BinaryIO::writeInt(out, messages.count());
    for (int i = 0; i < messages.count(); i++)
    {
        BinaryIO::writeRecord(out, messages[i]->getTypeTag(), *messages[i]);
    }

    int reactionTotal = 0;
    for (int i = 0; i < messages.count(); i++)
    {
        reactionTotal = reactionTotal + messages[i]->reactionEntries();
    }
    BinaryIO::writeInt(out, reactionTotal);
    for (int i = 0; i < messages.count(); i++)
    {
        for (int j = 0; j < messages[i]->reactionEntries(); j++)
        {
            BinaryIO::writeInt(out, messages[i]->getId());
            BinaryIO::writeInt(out, messages[i]->reactorAt(j));
            BinaryIO::writeInt(out, messages[i]->reactionAt(j));
        }
    }
}

void Chat::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    userA = BinaryIO::readInt(in);
    userB = BinaryIO::readInt(in);
    if (userA <= 0 || userB <= 0 || userA == userB)
    {
        throw FileException("The members of a chat are damaged");
    }
    createdAt = Time(BinaryIO::readLong(in));

    int total = BinaryIO::readInt(in);
    if (total < 0 || total > 100000)
    {
        throw FileException("The message count of a chat is damaged");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        Message* message = MessageFactory::createEmpty(tag);
        try
        {
            std::istringstream stream(block, std::ios::binary);
            message->read(stream);
        }
        catch (...)
        {
            delete message;
            throw;
        }
        messages.add(message);
    }

    if (in.peek() != std::char_traits<char>::eof())
    {
        int reactionTotal = BinaryIO::readInt(in);
        if (reactionTotal < 0 || reactionTotal > 100000)
        {
            throw FileException("The reactions of a chat are damaged");
        }
        for (int i = 0; i < reactionTotal; i++)
        {
            int messageId = BinaryIO::readInt(in);
            int userId = BinaryIO::readInt(in);
            int code = BinaryIO::readInt(in);
            Message* message = findMessage(messageId);
            if (message == nullptr || !Message::isValidReaction(code))
            {
                throw FileException("A reaction in the file is damaged");
            }
            message->setReaction(userId, code);
        }
    }

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}