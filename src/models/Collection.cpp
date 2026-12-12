#include "models/Collection.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Collection::nextId = 1;

Collection::Collection()
    : id(0), ownerId(0), name(""), mainList(false)
{
}

Collection::Collection(int owner, const std::string& collectionName, bool isMainList)
    : id(0), ownerId(owner), name(""), mainList(isMainList)
{
    if (owner <= 0)
    {
        throw ValidationException("A collection needs an owner");
    }
    setName(collectionName);
    id = nextId;
    nextId++;
}

int Collection::peekNextId()
{
    return nextId;
}

void Collection::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Collection::getId() const
{
    return id;
}

int Collection::getOwnerId() const
{
    return ownerId;
}

const std::string& Collection::getName() const
{
    return name;
}

bool Collection::isMainList() const
{
    return mainList;
}

void Collection::setName(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A collection needs a name");
    }
    if (value.length() > 30)
    {
        throw ValidationException("Collection name must be at most 30 characters");
    }
    name = value;
}

bool Collection::hasPost(int postId) const
{
    return postIds.contains(postId);
}

void Collection::addPost(int postId)
{
    if (postId <= 0)
    {
        throw ValidationException("That post does not exist");
    }
    if (!postIds.contains(postId))
    {
        postIds.add(postId);
    }
}

bool Collection::removePost(int postId)
{
    return postIds.removeItem(postId);
}

int Collection::postCount() const
{
    return postIds.count();
}

int Collection::postIdAt(int index) const
{
    return postIds[index];
}

void Collection::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, ownerId);
    BinaryIO::writeString(out, name);
    BinaryIO::writeBool(out, mainList);
    BinaryIO::writeInt(out, postIds.count());
    for (int i = 0; i < postIds.count(); i++)
    {
        BinaryIO::writeInt(out, postIds[i]);
    }
}

void Collection::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    ownerId = BinaryIO::readInt(in);
    if (ownerId <= 0)
    {
        throw FileException("A collection owner in the file is damaged");
    }
    setName(BinaryIO::readString(in));
    mainList = BinaryIO::readBool(in);
    int total = BinaryIO::readInt(in);
    if (total < 0 || total > 100000)
    {
        throw FileException("The post list of a collection is damaged");
    }
    postIds.clear();
    for (int i = 0; i < total; i++)
    {
        postIds.add(BinaryIO::readInt(in));
    }
    if (id >= nextId)
    {
        nextId = id + 1;
    }
}
