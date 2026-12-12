#pragma once
#include <string>

class FileCipher
{
private:
    static std::string key;
    static bool keyReady;

    static void ready();
    static void loadKey();

public:
    static bool isEncrypted(const std::string& bytes);
    static std::string encrypt(const std::string& plain);
    static std::string decrypt(const std::string& sealed, const std::string& fileName);
};
