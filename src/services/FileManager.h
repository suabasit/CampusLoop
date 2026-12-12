#pragma once
#include <string>

class FileManager
{
public:
    static std::string path(const std::string& name);
    static std::string tempPath(const std::string& name);
    static void ensureDataFolder();
    static bool exists(const std::string& name);
    static void commit(const std::string& name);
    static std::string readData(const std::string& name);
    static bool isProtected(const std::string& name);
    static void appendLine(const std::string& name, const std::string& line);
};