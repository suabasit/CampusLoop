#include "models/CarouselPost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

CarouselPost::CarouselPost()
    : Post()
{
}

CarouselPost::CarouselPost(int authorId, const std::string& caption)
    : Post(authorId)
{
    setCaption(caption);
}

int CarouselPost::getMaxImages()
{
    return maxImages;
}

void CarouselPost::addImage(const std::string& name)
{
    if (TextParser::isBlank(name))
    {
        throw ValidationException("A carousel picture needs a name");
    }
    if (images.count() >= maxImages)
    {
        throw ValidationException("A carousel can hold at most 5 pictures");
    }
    images.add(name);
}

int CarouselPost::imageCount() const
{
    return images.count();
}

const std::string& CarouselPost::operator[](int index) const
{
    return images[index];
}

unsigned char CarouselPost::getTypeTag() const
{
    return PostTypeCarousel;
}

std::string CarouselPost::getTypeName() const
{
    return "Carousel";
}

void CarouselPost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeInt(out, images.count());
    for (int i = 0; i < images.count(); i++)
    {
        BinaryIO::writeString(out, images[i]);
    }
}

void CarouselPost::read(std::istream& in)
{
    Post::read(in);
    int total = BinaryIO::readInt(in);
    if (total < 1 || total > maxImages)
    {
        throw FileException("The picture count of a carousel is damaged");
    }
    images.clear();
    for (int i = 0; i < total; i++)
    {
        images.add(BinaryIO::readString(in));
    }
}

void CarouselPost::collectImages(List<std::string>& result) const
{
    for (int i = 0; i < images.count(); i++)
    {
        result.add(images[i]);
    }
}