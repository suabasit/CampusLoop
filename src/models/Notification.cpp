#include "models/Notification.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

int Notification::nextId = 1;

Notification::Notification()
    : id(0), recipientId(0), actorId(0), createdAt(Time::now()), seen(false)
{
}

Notification::Notification(int recipient, int actor)
    : id(0), recipientId(recipient), actorId(actor), createdAt(Time::now()), seen(false)
{
    if (recipient <= 0 || actor <= 0)
    {
        throw ValidationException("A notification needs a recipient and an actor");
    }
    id = nextId;
    nextId++;
}

Notification::~Notification()
{
}

int Notification::peekNextId()
{
    return nextId;
}

void Notification::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Notification::getId() const
{
    return id;
}

int Notification::getRecipientId() const
{
    return recipientId;
}

int Notification::getActorId() const
{
    return actorId;
}

const Time& Notification::getCreatedAt() const
{
    return createdAt;
}

bool Notification::isRead() const
{
    return seen;
}

void Notification::markRead()
{
    seen = true;
}

int Notification::getTargetId() const
{
    return actorId;
}

void Notification::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, recipientId);
    BinaryIO::writeInt(out, actorId);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    BinaryIO::writeBool(out, seen);
}

void Notification::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    recipientId = BinaryIO::readInt(in);
    actorId = BinaryIO::readInt(in);
    createdAt = Time(BinaryIO::readLong(in));
    seen = BinaryIO::readBool(in);

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}