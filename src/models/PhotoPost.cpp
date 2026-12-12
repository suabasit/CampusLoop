#include "models/PhotoPost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

PhotoPost::PhotoPost()
    : Post(), imageName("")
{
}

PhotoPost::PhotoPost(int authorId, const std::string& caption, const std::string& image)
    : Post(authorId), imageName("")
{
    setCaption(caption);
    setImageName(image);
}

const std::string& PhotoPost::getImageName() const
{
    return imageName;
}

void PhotoPost::setImageName(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A photo post needs a picture");
    }
    if (value.length() > 200)
    {
        throw ValidationException("Picture name is too long");
    }
    imageName = value;
}

unsigned char PhotoPost::getTypeTag() const
{
    return PostTypePhoto;
}

std::string PhotoPost::getTypeName() const
{
    return "Photo";
}

std::string PhotoPost::getPreview() const
{
    if (getCaption().empty())
    {
        return "Photo";
    }
    return getCaption();
}

void PhotoPost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeString(out, imageName);
}

void PhotoPost::read(std::istream& in)
{
    Post::read(in);
    setImageName(BinaryIO::readString(in));
}

void PhotoPost::collectImages(List<std::string>& result) const
{
    result.add(imageName);
}