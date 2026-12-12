#pragma once
#include <string>
#include "core/List.h"

class TextParser
{
public:
    static bool isWordChar(char c);
    static bool isBlank(const std::string& text);
    static std::string toLower(const std::string& text);
    static std::string withoutMarks(const std::string& text);
    static bool containsIgnoreCase(const std::string& text, const std::string& part);
    static bool nextToken(const std::string& text, int from, int& begin, int& end);
    static void extractTags(const std::string& text, List<std::string>& result);
    static void extractMentions(const std::string& text, List<std::string>& result);
};
