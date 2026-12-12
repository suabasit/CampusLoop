#include "models/PhotoMessage.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

PhotoMessage::PhotoMessage()
    : Message(), imageName("")
{
}

PhotoMessage::PhotoMessage(int chatId, int senderId, const std::string& image)
    : Message(chatId, senderId), imageName("")
{
    setImageName(image);
}

const std::string& PhotoMessage::getImageName() const
{
    return imageName;
}

void PhotoMessage::setImageName(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A photo message needs a picture");
    }
    if (value.length() > 200)
    {
        throw ValidationException("Picture name is too long");
    }
    imageName = value;
}

unsigned char PhotoMessage::getTypeTag() const
{
    return MessageTypePhoto;
}

std::string PhotoMessage::getPreview() const
{
    return "Photo";
}

void PhotoMessage::write(std::ostream& out) const
{
    Message::write(out);
    BinaryIO::writeString(out, imageName);
}

void PhotoMessage::read(std::istream& in)
{
    Message::read(in);
    setImageName(BinaryIO::readString(in));
}