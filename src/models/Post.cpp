#include "models/Post.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Post::nextId = 1;

Post::Post()
    : id(0), authorId(0), caption(""), createdAt(Time::now()), draft(false), releaseAt(0), capsule(false)
{
}

Post::Post(int newAuthorId)
    : id(0), authorId(newAuthorId), caption(""), createdAt(Time::now()), draft(false), releaseAt(0), capsule(false)
{
    if (newAuthorId <= 0)
    {
        throw ValidationException("A post needs an author");
    }
    id = nextId;
    nextId++;
}

Post::~Post()
{
}

int Post::maxCaptionLength() const
{
    return 200;
}

bool Post::allowsEmptyCaption() const
{
    return true;
}

int Post::peekNextId()
{
    return nextId;
}

void Post::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Post::getId() const
{
    return id;
}

int Post::getAuthorId() const
{
    return authorId;
}

const std::string& Post::getCaption() const
{
    return caption;
}

// Makes sample data look like it was made earlier.
void Post::moveBack(long long seconds)
{
    createdAt = createdAt + (-seconds);
}

const Time& Post::getCreatedAt() const
{
    return createdAt;
}

void Post::setCaption(const std::string& value)
{
    int limit = maxCaptionLength();
    if (value.length() > static_cast<size_t>(limit))
    {
        throw ValidationException("Text must be at most " + std::to_string(limit) + " characters");
    }
    if (!allowsEmptyCaption() && TextParser::isBlank(value))
    {
        throw ValidationException("Text cannot be empty");
    }
    caption = value;
}

void Post::getTags(List<std::string>& result) const
{
    TextParser::extractTags(caption, result);
}

bool Post::hasTag(const std::string& tag) const
{
    List<std::string> tags;
    getTags(tags);
    return tags.contains(TextParser::toLower(tag));
}

std::string Post::getPreview() const
{
    return caption;
}

void Post::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeInt(out, authorId);
    BinaryIO::writeString(out, caption);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    writeLikes(out);
}

void Post::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    authorId = BinaryIO::readInt(in);
    setCaption(BinaryIO::readString(in));
    createdAt = Time(BinaryIO::readLong(in));
    readLikes(in);

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}

bool operator<(const Post& a, const Post& b)
{
    if (a.getShownAt() == b.getShownAt())
    {
        return a.getId() < b.getId();
    }
    return a.getShownAt() < b.getShownAt();
}

bool operator>(const Post& a, const Post& b)
{
    return b < a;
}

void Post::collectImages(List<std::string>& result) const
{
}

void Post::removeTraces(int userId)
{
    removeLikesBy(userId);
}
bool Post::isDraft() const
{
    return draft;
}

void Post::setDraft(bool value)
{
    draft = value;
}

void Post::markPublishedNow()
{
    draft = false;
    releaseAt = 0;
    capsule = false;
    createdAt = Time::now();
}

bool Post::hasRelease() const
{
    return releaseAt > 0;
}

Time Post::getReleaseTime() const
{
    return Time(releaseAt);
}

bool Post::isCapsule() const
{
    return capsule;
}

void Post::scheduleRelease(const Time& when, bool asCapsule)
{
    if (when <= Time::now())
    {
        throw ValidationException("Pick a time in the future");
    }
    releaseAt = when.getSeconds();
    capsule = asCapsule;
}

void Post::restoreRelease(long long seconds, bool asCapsule)
{
    if (seconds <= 0)
    {
        throw FileException("A release time in posts.dat is damaged");
    }
    releaseAt = seconds;
    capsule = asCapsule;
}

void Post::clearRelease()
{
    releaseAt = 0;
    capsule = false;
}

bool Post::isLiveAt(const Time& now) const
{
    if (draft)
    {
        return false;
    }
    if (releaseAt == 0)
    {
        return true;
    }
    return now.getSeconds() >= releaseAt;
}

Time Post::getShownAt() const
{
    if (releaseAt > 0)
    {
        return Time(releaseAt);
    }
    return createdAt;
}
