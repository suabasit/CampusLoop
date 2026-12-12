#include "services/BackupService.h"
#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "services/FileCipher.h"
#include <sstream>
#include <filesystem>
#include <fstream>

namespace
{
    namespace fs = std::filesystem;

    bool wanted(const fs::path& file)
    {
        std::string ext = file.extension().string();
        return ext == ".dat" || ext == ".txt" || ext == ".log";
    }

    int copyFolder(const std::string& from, const std::string& to)
    {
        std::error_code problem;
        fs::create_directories(to, problem);
        if (problem)
        {
            throw FileException("Could not create the folder " + to);
        }
        int copied = 0;
        fs::directory_iterator it(from, problem);
        if (problem)
        {
            throw FileException("Could not read the folder " + from);
        }
        fs::directory_iterator end;
        while (it != end)
        {
            if (it->is_regular_file() && wanted(it->path()))
            {
                fs::copy_file(it->path(), fs::path(to) / it->path().filename(), fs::copy_options::overwrite_existing, problem);
                if (problem)
                {
                    throw FileException("Could not copy " + it->path().filename().string());
                }
                copied++;
            }
            it.increment(problem);
            if (problem)
            {
                throw FileException("Could not read the folder " + from);
            }
        }
        return copied;
    }
}

int BackupService::backup()
{
    std::error_code problem;
    fs::remove_all("backup.tmp", problem);
    int copied = 0;
    try
    {
        copied = copyFolder("data", "backup.tmp");
    }
    catch (...)
    {
        fs::remove_all("backup.tmp", problem);
        throw;
    }
    fs::remove_all("backup", problem);
    fs::rename("backup.tmp", "backup", problem);
    if (problem)
    {
        throw FileException("Could not finish the backup");
    }
    return copied;
}

bool BackupService::hasValidBackup()
{
    std::ifstream file("backup/users.dat", std::ios::binary);
    if (!file)
    {
        return false;
    }
    std::ostringstream all;
    all << file.rdbuf();
    std::string bytes = all.str();
    try
    {
        if (FileCipher::isEncrypted(bytes))
        {
            bytes = FileCipher::decrypt(bytes, "users.dat");
        }
        std::istringstream in(bytes, std::ios::binary);
        int version = 0;
        int count = 0;
        BinaryIO::readHeader(in, version, count);
    }
    catch (const FileException&)
    {
        return false;
    }
    return true;
}

void BackupService::restore()
{
    if (!hasValidBackup())
    {
        throw FileException("There is no valid backup to restore");
    }
    std::error_code problem;
    fs::remove_all("data.tmp", problem);
    try
    {
        copyFolder("backup", "data.tmp");
    }
    catch (...)
    {
        fs::remove_all("data.tmp", problem);
        throw;
    }
    fs::remove_all("data.old", problem);
    fs::rename("data", "data.old", problem);
    if (problem)
    {
        fs::remove_all("data.tmp", problem);
        throw FileException("Could not replace the data folder");
    }
    fs::rename("data.tmp", "data", problem);
    if (problem)
    {
        std::error_code undo;
        fs::rename("data.old", "data", undo);
        throw FileException("Could not finish the restore");
    }
    fs::remove_all("data.old", problem);
}