#include "services/Config.h"
#include "services/FileManager.h"
#include "core/Exceptions.h"
#include <fstream>

void Config::load()
{
    keys.clear();
    values.clear();
    if (!FileManager::exists("config.txt"))
    {
        return;
    }

    std::ifstream in(FileManager::path("config.txt"));
    if (!in)
    {
        throw FileException("Could not open config.txt");
    }

    std::string line;
    while (std::getline(in, line))
    {
        size_t cut = line.find('=');
        if (cut == std::string::npos || cut == 0)
        {
            continue;
        }
        setText(line.substr(0, cut), line.substr(cut + 1));
    }
}

void Config::save() const
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("config.txt"));
    if (!out)
    {
        throw FileException("Could not open config.txt for saving");
    }
    out << toText();
    out.close();
    FileManager::commit("config.txt");
}

std::string Config::toText() const
{
    std::string result = "";
    for (int i = 0; i < keys.count(); i++)
    {
        result += keys[i] + "=" + values[i] + "\n";
    }
    return result;
}

bool Config::hasKey(const std::string& key) const
{
    return keys.contains(key);
}

void Config::setText(const std::string& key, const std::string& value)
{
    int index = keys.indexOf(key);
    if (index == -1)
    {
        keys.add(key);
        values.add(value);
        return;
    }
    values[index] = value;
}

void Config::setInt(const std::string& key, int value)
{
    setText(key, std::to_string(value));
}

std::string Config::getText(const std::string& key, const std::string& fallback) const
{
    int index = keys.indexOf(key);
    if (index == -1)
    {
        return fallback;
    }
    return values[index];
}

int Config::getInt(const std::string& key, int fallback) const
{
    std::string text = getText(key, "");
    if (text.empty())
    {
        return fallback;
    }
    int result = fallback;
    try
    {
        result = std::stoi(text);
    }
    catch (...)
    {
        result = fallback;
    }
    return result;
}
