#pragma once
#include <string>
#include "raylib.h"

class Picture
{
private:
    Image image;

    void release();

public:
    Picture();
    explicit Picture(const std::string& filePath);
    Picture(int width, int height, Color fill);
    Picture(const Picture& other);
    Picture(Picture&& other) noexcept;
    Picture& operator=(const Picture& other);
    Picture& operator=(Picture&& other) noexcept;
    ~Picture();

    bool isLoaded() const;
    int width() const;
    int height() const;
    Image& raw();
    const Image& raw() const;

    Picture& cropSquare();
    Picture& crop(int x, int y, int side);
    Picture& resizeMax(int longestSide);

    static Picture gradient(int width, int height, Color top, Color bottom);

    Picture& makeRgba();
    unsigned char* pixels();
    Texture2D makeTexture() const;
    bool save(const std::string& filePath) const;
};