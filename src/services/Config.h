#pragma once
#include <string>
#include "core/List.h"

class Config
{
private:
    List<std::string> keys;
    List<std::string> values;

public:
    void load();
    void save() const;
    std::string toText() const;
    bool hasKey(const std::string& key) const;

    void setText(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);

    std::string getText(const std::string& key, const std::string& fallback) const;
    int getInt(const std::string& key, int fallback) const;
};
