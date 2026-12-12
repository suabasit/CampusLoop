#include "models/Likeable.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

Likeable::~Likeable()
{
}

bool Likeable::toggleLike(int userId)
{
    if (likers.contains(userId))
    {
        likers.removeItem(userId);
        return false;
    }
    likers.add(userId);
    return true;
}

bool Likeable::isLikedBy(int userId) const
{
    return likers.contains(userId);
}

int Likeable::likeCount() const
{
    return likers.count();
}

int Likeable::getLikerId(int index) const
{
    return likers[index];
}

void Likeable::removeLikesBy(int userId)
{
    likers.removeItem(userId);
}

void Likeable::writeLikes(std::ostream& out) const
{
    BinaryIO::writeInt(out, likers.count());
    for (int i = 0; i < likers.count(); i++)
    {
        BinaryIO::writeInt(out, likers[i]);
    }
}

void Likeable::readLikes(std::istream& in)
{
    int total = BinaryIO::readInt(in);
    if (total < 0 || total > 100000)
    {
        throw FileException("The like list in the file is damaged");
    }
    likers.clear();
    for (int i = 0; i < total; i++)
    {
        likers.add(BinaryIO::readInt(in));
    }
}