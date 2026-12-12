#pragma once
#include <string>

class Hasher
{
public:
    static std::string hash(const std::string& password, const std::string& salt);
};