#pragma once
#include <string>

class PictureReceiver
{
public:
    virtual ~PictureReceiver() = default;
    virtual void onFileChosen(const std::string& path) = 0;
};