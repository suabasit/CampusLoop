#pragma once
#include <string>

// Asks the user for a picture. open() shows the picker and takePicked() hands
// over the result once, because in a browser the choice arrives frames later.
class FileDialog
{
private:
    static std::string picked;

    static bool pickPicture(std::string& path);

public:
    static bool isAvailable();
    static void open();
    static bool takePicked(std::string& path);
};
