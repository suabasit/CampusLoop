#include "models/Story.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Story::nextId = 1;

Story::Story()
    : id(0), authorId(0), imageName(""), caption(""), createdAt(Time::now())
{
}

Story::Story(int author, const std::string& image, const std::string& text)
    : id(0), authorId(author), imageName(image), caption(""), createdAt(Time::now())
{
    if (author <= 0)
    {
        throw ValidationException("A story needs an author");
    }
    if (image.empty())
    {
        throw ValidationException("Pick a picture for your story");
    }
    if (text.length() > 100)
    {
        throw ValidationException("A story caption must be at most 100 characters");
    }
    if (!TextParser::isBlank(text))
    {
        caption = text;
    }
    id = nextId;
    nextId++;
}

int Story::peekNextId()
{
    return nextId;
}

void Story::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Story::getId() const
{
    return id;
}

int Story::getAuthorId() const
{
    return authorId;
}

const std::string& Story::getImageName() const
{
    return imageName;
}

const std::string& Story::getCaption() const
{
    return caption;
}

// Makes sample data look like it was made earlier.
void Story::moveBack(long long seconds)
{
    createdAt = createdAt + (-seconds);
}

const Time& Story::getCreatedAt() const
{
    return createdAt;
}

Time Story::getExpiry() const
{
    return createdAt + lifeSeconds;
}

bool Story::isActiveAt(const Time& moment) const
{
    return moment < getExpiry();
}

bool Story::isActive() const
{
    return isActiveAt(Time::now());
}

bool Story::isSeenBy(int userId) const
{
    if (userId == authorId)
    {
        return true;
    }
    return viewers.contains(userId);
}

bool Story::markSeenBy(int userId)
{
    if (userId <= 0 || userId == authorId)
    {
        return false;
    }
    if (viewers.contains(userId))
    {
        return false;
    }
    viewers.add(userId);
    return true;
}

bool Story::removeViewer(int userId)
{
    return viewers.removeItem(userId);
}

int Story::viewerCount() const
{
    return viewers.count();
}

int Story::viewerAt(int index) const
{
    return viewers[index];
}

void Story::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, authorId);
    BinaryIO::writeString(out, imageName);
    BinaryIO::writeString(out, caption);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    BinaryIO::writeInt(out, viewers.count());
    for (int i = 0; i < viewers.count(); i++)
    {
        BinaryIO::writeInt(out, viewers[i]);
    }
}

void Story::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    authorId = BinaryIO::readInt(in);
    if (id <= 0 || authorId <= 0)
    {
        throw FileException("A story in the file is damaged");
    }
    imageName = BinaryIO::readString(in);
    caption = BinaryIO::readString(in);
    createdAt = Time(BinaryIO::readLong(in));
    viewers.clear();
    int total = BinaryIO::readInt(in);
    if (total < 0)
    {
        throw FileException("A story in the file is damaged");
    }
    for (int i = 0; i < total; i++)
    {
        viewers.add(BinaryIO::readInt(in));
    }
    if (id >= nextId)
    {
        nextId = id + 1;
    }
}
