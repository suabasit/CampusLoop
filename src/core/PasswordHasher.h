#pragma once
#include <string>

class PasswordHasher
{
private:
    static void ready();

public:
    static std::string hash(const std::string& password);
    static bool verify(const std::string& stored, const std::string& password);
    static bool isStrong(const std::string& stored);
    static bool needsRehash(const std::string& stored);
    static std::string libraryVersion();
};
