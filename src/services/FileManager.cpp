#include "services/FileManager.h"
#include "core/Exceptions.h"
#include "services/FileCipher.h"
#include <sstream>
#include <filesystem>
#include <fstream>

std::string FileManager::path(const std::string& name)
{
    return "data/" + name;
}

std::string FileManager::tempPath(const std::string& name)
{
    return path(name) + ".tmp";
}

void FileManager::ensureDataFolder()
{
    std::error_code problem;
    std::filesystem::create_directories("data", problem);
    if (problem)
    {
        throw FileException("Could not create the data folder");
    }
}

bool FileManager::exists(const std::string& name)
{
    std::error_code problem;
    bool found = std::filesystem::exists(path(name), problem);
    if (problem)
    {
        return false;
    }
    return found;
}

bool FileManager::isProtected(const std::string& name)
{
    if (name == "cipher_key.dat")
    {
        return false;
    }
    return name.length() > 4 && name.compare(name.length() - 4, 4, ".dat") == 0;
}

std::string FileManager::readData(const std::string& name)
{
    std::ifstream in(path(name), std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open " + name);
    }
    std::ostringstream all;
    all << in.rdbuf();
    std::string bytes = all.str();
    if (FileCipher::isEncrypted(bytes))
    {
        return FileCipher::decrypt(bytes, name);
    }
    return bytes;
}

void FileManager::commit(const std::string& name)
{
    if (isProtected(name))
    {
        std::string plain;
        {
            std::ifstream in(tempPath(name), std::ios::binary);
            if (!in)
            {
                throw FileException("Could not finish saving " + name);
            }
            std::ostringstream all;
            all << in.rdbuf();
            plain = all.str();
        }
        std::string sealed = FileCipher::encrypt(plain);
        std::ofstream out(tempPath(name), std::ios::binary | std::ios::trunc);
        if (!out)
        {
            throw FileException("Could not finish saving " + name);
        }
        out.write(sealed.data(), static_cast<std::streamsize>(sealed.length()));
        out.close();
        if (!out)
        {
            throw FileException("Could not finish saving " + name);
        }
    }
    std::error_code problem;
    std::filesystem::rename(tempPath(name), path(name), problem);
    if (problem)
    {
        throw FileException("Could not finish saving " + name);
    }
}

void FileManager::appendLine(const std::string& name, const std::string& line)
{
    std::ofstream out(path(name), std::ios::app);
    if (!out)
    {
        throw FileException("Could not open " + name);
    }
    out << line << "\n";
}