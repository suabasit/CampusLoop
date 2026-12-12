#include "services/Picture.h"
#include "services/ImageDecoder.h"
#include <cstring>

Picture::Picture()
    : image(Image{})
{
}

Picture::Picture(const std::string& filePath)
    : image(Image{})
{
    image = LoadImage(filePath.c_str());
    if (image.data != nullptr)
    {
        return;
    }
    image = Image{};
    int pictureWidth = 0;
    int pictureHeight = 0;
    std::string pixels;
    if (!ImageDecoder::decode(filePath, pictureWidth, pictureHeight, pixels))
    {
        return;
    }
    void* data = MemAlloc(static_cast<unsigned int>(pixels.size()));
    if (data == nullptr)
    {
        return;
    }
    std::memcpy(data, pixels.data(), pixels.size());
    image.data = data;
    image.width = pictureWidth;
    image.height = pictureHeight;
    image.mipmaps = 1;
    image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
}

Picture::Picture(int width, int height, Color fill)
    : image(Image{})
{
    if (width > 0 && height > 0)
    {
        image = GenImageColor(width, height, fill);
    }
}

Picture::Picture(const Picture& other)
    : image(Image{})
{
    if (other.image.data != nullptr)
    {
        image = ImageCopy(other.image);
    }
}

Picture::Picture(Picture&& other) noexcept
    : image(other.image)
{
    other.image = Image{};
}

Picture& Picture::operator=(const Picture& other)
{
    if (this == &other)
    {
        return *this;
    }
    release();
    if (other.image.data != nullptr)
    {
        image = ImageCopy(other.image);
    }
    return *this;
}

Picture& Picture::operator=(Picture&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    release();
    image = other.image;
    other.image = Image{};
    return *this;
}

Picture::~Picture()
{
    release();
}

void Picture::release()
{
    if (image.data != nullptr)
    {
        UnloadImage(image);
    }
    image = Image{};
}

bool Picture::isLoaded() const
{
    return image.data != nullptr;
}

int Picture::width() const
{
    return image.width;
}

int Picture::height() const
{
    return image.height;
}

Image& Picture::raw()
{
    return image;
}

const Image& Picture::raw() const
{
    return image;
}

Picture& Picture::cropSquare()
{
    if (!isLoaded())
    {
        return *this;
    }
    int side = image.width;
    if (image.height < side)
    {
        side = image.height;
    }
    int x = (image.width - side) / 2;
    int y = (image.height - side) / 2;
    return crop(x, y, side);
}

Picture& Picture::crop(int x, int y, int side)
{
    if (!isLoaded() || side <= 0)
    {
        return *this;
    }
    if (x < 0)
    {
        x = 0;
    }
    if (y < 0)
    {
        y = 0;
    }
    if (x + side > image.width)
    {
        side = image.width - x;
    }
    if (y + side > image.height)
    {
        side = image.height - y;
    }
    if (side <= 0)
    {
        return *this;
    }
    ImageCrop(&image, Rectangle{ static_cast<float>(x), static_cast<float>(y), static_cast<float>(side), static_cast<float>(side) });
    return *this;
}

Picture& Picture::resizeMax(int longestSide)
{
    if (!isLoaded() || longestSide <= 0)
    {
        return *this;
    }
    int longest = image.width;
    if (image.height > longest)
    {
        longest = image.height;
    }
    if (longest <= longestSide)
    {
        return *this;
    }
    int newWidth = image.width * longestSide / longest;
    int newHeight = image.height * longestSide / longest;
    if (newWidth < 1)
    {
        newWidth = 1;
    }
    if (newHeight < 1)
    {
        newHeight = 1;
    }
    ImageResize(&image, newWidth, newHeight);
    return *this;
}

Texture2D Picture::makeTexture() const
{
    return LoadTextureFromImage(image);
}

bool Picture::save(const std::string& filePath) const
{
    if (!isLoaded())
    {
        return false;
    }
    return ExportImage(image, filePath.c_str());
}

Picture Picture::gradient(int width, int height, Color top, Color bottom)
{
    Picture result;
    if (width > 0 && height > 0)
    {
        result.image = GenImageGradientLinear(width, height, 0, top, bottom);
    }
    return result;
}

Picture& Picture::makeRgba()
{
    if (isLoaded() && image.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
    {
        ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    }
    return *this;
}

unsigned char* Picture::pixels()
{
    return static_cast<unsigned char*>(image.data);
}