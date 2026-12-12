#include "models/Follow.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

Follow::Follow()
    : followerId(0), followeeId(0), status(FollowAccepted), createdAt(Time::now())
{
}

Follow::Follow(int follower, int followee, bool needsApproval)
    : followerId(follower), followeeId(followee), status(FollowAccepted), createdAt(Time::now())
{
    if (follower <= 0 || followee <= 0)
    {
        throw ValidationException("A follow needs two accounts");
    }
    if (follower == followee)
    {
        throw ValidationException("You cannot follow yourself");
    }
    if (needsApproval)
    {
        status = FollowPending;
    }
}

int Follow::getFollowerId() const
{
    return followerId;
}

int Follow::getFolloweeId() const
{
    return followeeId;
}

FollowStatus Follow::getStatus() const
{
    return status;
}

const Time& Follow::getCreatedAt() const
{
    return createdAt;
}

bool Follow::isPending() const
{
    return status == FollowPending;
}

bool Follow::isAccepted() const
{
    return status == FollowAccepted;
}

bool Follow::isDeclined() const
{
    return status == FollowDeclined;
}

void Follow::accept()
{
    if (status != FollowPending)
    {
        throw ValidationException("This request was already answered");
    }
    status = FollowAccepted;
}

void Follow::decline()
{
    if (status != FollowPending)
    {
        throw ValidationException("This request was already answered");
    }
    status = FollowDeclined;
}

void Follow::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, followerId);
    BinaryIO::writeInt(out, followeeId);
    BinaryIO::writeByte(out, static_cast<unsigned char>(status));
    BinaryIO::writeLong(out, createdAt.getSeconds());
}

void Follow::read(std::istream& in)
{
    followerId = BinaryIO::readInt(in);
    followeeId = BinaryIO::readInt(in);
    unsigned char code = BinaryIO::readByte(in);
    if (code == FollowPending)
    {
        status = FollowPending;
    }
    else if (code == FollowAccepted)
    {
        status = FollowAccepted;
    }
    else if (code == FollowDeclined)
    {
        status = FollowDeclined;
    }
    else
    {
        throw FileException("A follow status in the file is damaged");
    }
    createdAt = Time(BinaryIO::readLong(in));
}