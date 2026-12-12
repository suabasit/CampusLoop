#include "models/LostFoundPost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

LostFoundPost::LostFoundPost()
    : Post(), found(false), item(""), place(""), status(LostFoundOpen)
{
}

LostFoundPost::LostFoundPost(int authorId, bool foundItem, const std::string& itemName, const std::string& placeName, const std::string& description)
    : Post(authorId), found(foundItem), item(""), place(""), status(LostFoundOpen)
{
    setItem(itemName);
    setPlace(placeName);
    setCaption(description);
}

bool LostFoundPost::isFoundItem() const
{
    return found;
}

const std::string& LostFoundPost::getItem() const
{
    return item;
}

const std::string& LostFoundPost::getPlace() const
{
    return place;
}

LostFoundStatus LostFoundPost::getStatus() const
{
    return status;
}

std::string LostFoundPost::getStatusName() const
{
    if (status == LostFoundClaimed)
    {
        return "Claimed";
    }
    return "Open";
}

bool LostFoundPost::isOpen() const
{
    return status == LostFoundOpen;
}

void LostFoundPost::setItem(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("The item needs a name");
    }
    if (value.length() > 60)
    {
        throw ValidationException("Item name must be at most 60 characters");
    }
    item = value;
}

void LostFoundPost::setPlace(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("The place cannot be empty");
    }
    if (value.length() > 60)
    {
        throw ValidationException("Place must be at most 60 characters");
    }
    place = value;
}

void LostFoundPost::claim(int userId)
{
    if (userId != getAuthorId())
    {
        throw PermissionException("Only the poster can mark this item as claimed");
    }
    if (status == LostFoundClaimed)
    {
        throw ValidationException("This item is already claimed");
    }
    status = LostFoundClaimed;
}

unsigned char LostFoundPost::getTypeTag() const
{
    return PostTypeLostFound;
}

std::string LostFoundPost::getTypeName() const
{
    return "Lost and Found";
}

std::string LostFoundPost::getPreview() const
{
    return item;
}

void LostFoundPost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeBool(out, found);
    BinaryIO::writeString(out, item);
    BinaryIO::writeString(out, place);
    BinaryIO::writeByte(out, static_cast<unsigned char>(status));
}

void LostFoundPost::read(std::istream& in)
{
    Post::read(in);
    found = BinaryIO::readBool(in);
    setItem(BinaryIO::readString(in));
    setPlace(BinaryIO::readString(in));
    unsigned char code = BinaryIO::readByte(in);
    if (code == LostFoundOpen)
    {
        status = LostFoundOpen;
    }
    else if (code == LostFoundClaimed)
    {
        status = LostFoundClaimed;
    }
    else
    {
        throw FileException("The status of a lost and found post is damaged");
    }
}