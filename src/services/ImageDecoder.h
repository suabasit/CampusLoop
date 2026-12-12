#pragma once
#include <string>

class ImageDecoder
{
public:
    static bool decode(const std::string& path, int& width, int& height, std::string& pixels);
};
