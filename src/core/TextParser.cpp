#include "core/TextParser.h"
#include <cctype>

bool TextParser::isWordChar(char c)
{
    unsigned char value = static_cast<unsigned char>(c);
    if (std::isalnum(value))
    {
        return true;
    }
    if (c == '_')
    {
        return true;
    }
    return false;
}

bool TextParser::isBlank(const std::string& text)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\n')
        {
            return false;
        }
    }
    return true;
}

std::string TextParser::toLower(const std::string& text)
{
    std::string result = text;
    for (size_t i = 0; i < result.length(); i++)
    {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool TextParser::containsIgnoreCase(const std::string& text, const std::string& part)
{
    std::string big = toLower(text);
    std::string small = toLower(part);
    return big.find(small) != std::string::npos;
}

bool TextParser::nextToken(const std::string& text, int from, int& begin, int& end)
{
    int length = static_cast<int>(text.length());
    for (int i = from; i < length; i++)
    {
        if (text[i] != '#' && text[i] != '@')
        {
            continue;
        }
        if (i > 0 && isWordChar(text[i - 1]))
        {
            continue;
        }
        int j = i + 1;
        while (j < length)
        {
            if (isWordChar(text[j]))
            {
                j++;
                continue;
            }
            if (text[i] == '@' && text[j] == '.' && j + 1 < length && isWordChar(text[j + 1]))
            {
                j++;
                continue;
            }
            break;
        }
        if (j == i + 1)
        {
            continue;
        }
        begin = i;
        end = j;
        return true;
    }
    return false;
}

void TextParser::extractTags(const std::string& text, List<std::string>& result)
{
    int begin = 0;
    int end = 0;
    int from = 0;
    while (nextToken(text, from, begin, end))
    {
        if (text[begin] == '#')
        {
            std::string tag = toLower(text.substr(begin + 1, end - begin - 1));
            if (!result.contains(tag))
            {
                result.add(tag);
            }
        }
        from = end;
    }
}

void TextParser::extractMentions(const std::string& text, List<std::string>& result)
{
    int begin = 0;
    int end = 0;
    int from = 0;
    while (nextToken(text, from, begin, end))
    {
        if (text[begin] == '@')
        {
            std::string name = toLower(text.substr(begin + 1, end - begin - 1));
            if (!result.contains(name))
            {
                result.add(name);
            }
        }
        from = end;
    }
}

// For one-line previews: drops *bold* stars and :emoji: names.
std::string TextParser::withoutMarks(const std::string& text)
{
    std::string result = "";
    size_t i = 0;
    while (i < text.length())
    {
        char c = text[i];
        bool wordStart = i == 0 || text[i - 1] == ' ' || text[i - 1] == '\n';
        if (c == ':')
        {
            size_t end = i + 1;
            while (end < text.length() && (std::islower(static_cast<unsigned char>(text[end])) || text[end] == '_'))
            {
                end++;
            }
            if (end > i + 1 && end < text.length() && text[end] == ':')
            {
                i = end + 1;
                if (i < text.length() && text[i] == ' ' && (result.empty() || result.back() == ' '))
                {
                    i++;
                }
                continue;
            }
        }
        if (c == '*' && wordStart)
        {
            size_t close = text.find('*', i + 1);
            if (close != std::string::npos && close > i + 1)
            {
                result += withoutMarks(text.substr(i + 1, close - i - 1));
                i = close + 1;
                continue;
            }
        }
        result += c;
        i++;
    }
    return result;
}
