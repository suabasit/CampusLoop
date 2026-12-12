#include "models/Highlight.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Highlight::nextId = 1;

Highlight::Highlight()
    : id(0), ownerId(0), name("")
{
}

Highlight::Highlight(int owner, const std::string& highlightName)
    : id(0), ownerId(owner), name("")
{
    if (owner <= 0)
    {
        throw ValidationException("A highlight needs an owner");
    }
    setName(highlightName);
    id = nextId;
    nextId++;
}

int Highlight::peekNextId()
{
    return nextId;
}

void Highlight::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Highlight::getId() const
{
    return id;
}

int Highlight::getOwnerId() const
{
    return ownerId;
}

const std::string& Highlight::getName() const
{
    return name;
}

void Highlight::setName(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("Give the highlight a name");
    }
    if (value.length() > 20)
    {
        throw ValidationException("A highlight name must be at most 20 characters");
    }
    name = value;
}

void Highlight::setStories(const List<int>& ids)
{
    if (ids.isEmpty())
    {
        throw ValidationException("Pick at least one story");
    }
    List<int> fresh;
    for (int i = 0; i < ids.count(); i++)
    {
        if (ids[i] > 0 && !fresh.contains(ids[i]))
        {
            fresh.add(ids[i]);
        }
    }
    if (fresh.isEmpty())
    {
        throw ValidationException("Pick at least one story");
    }
    storyIds = fresh;
}

bool Highlight::hasStory(int storyId) const
{
    return storyIds.contains(storyId);
}

bool Highlight::removeStory(int storyId)
{
    return storyIds.removeItem(storyId);
}

int Highlight::storyCount() const
{
    return storyIds.count();
}

int Highlight::storyIdAt(int index) const
{
    return storyIds[index];
}

int Highlight::coverStoryId() const
{
    if (storyIds.isEmpty())
    {
        return 0;
    }
    return storyIds[0];
}

void Highlight::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, ownerId);
    BinaryIO::writeString(out, name);
    BinaryIO::writeInt(out, storyIds.count());
    for (int i = 0; i < storyIds.count(); i++)
    {
        BinaryIO::writeInt(out, storyIds[i]);
    }
}

void Highlight::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    ownerId = BinaryIO::readInt(in);
    if (id <= 0 || ownerId <= 0)
    {
        throw FileException("A highlight in the file is damaged");
    }
    name = BinaryIO::readString(in);
    storyIds.clear();
    int total = BinaryIO::readInt(in);
    if (total < 0)
    {
        throw FileException("A highlight in the file is damaged");
    }
    for (int i = 0; i < total; i++)
    {
        storyIds.add(BinaryIO::readInt(in));
    }
    if (id >= nextId)
    {
        nextId = id + 1;
    }
}
