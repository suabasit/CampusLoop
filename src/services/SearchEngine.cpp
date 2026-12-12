#include "services/SearchEngine.h"
#include "core/TextParser.h"

namespace
{
    bool startsWith(const std::string& text, const std::string& part)
    {
        return TextParser::toLower(text).find(TextParser::toLower(part)) == 0;
    }

    bool personStartsWith(const Account& account, const std::string& query)
    {
        if (startsWith(account.getUsername(), query))
        {
            return true;
        }
        if (startsWith(account.getDisplayName(), query))
        {
            return true;
        }
        return false;
    }

    bool personContains(const Account& account, const std::string& query)
    {
        if (TextParser::containsIgnoreCase(account.getUsername(), query))
        {
            return true;
        }
        if (TextParser::containsIgnoreCase(account.getDisplayName(), query))
        {
            return true;
        }
        if (TextParser::containsIgnoreCase(account.getIdentifier(), query))
        {
            return true;
        }
        return false;
    }
}

void SearchEngine::sortNewestFirst(List<Post*>& list)
{
    for (int i = 1; i < list.count(); i++)
    {
        Post* current = list[i];
        int j = i - 1;
        while (j >= 0 && *list[j] < *current)
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = current;
    }
}

void SearchEngine::findPeople(const UserManager& users, const std::string& query, List<Account*>& result)
{
    if (TextParser::isBlank(query))
    {
        return;
    }
    for (int i = 0; i < users.count(); i++)
    {
        if (personStartsWith(*users.at(i), query))
        {
            result.add(users.at(i));
        }
    }
    for (int i = 0; i < users.count(); i++)
    {
        if (!result.contains(users.at(i)) && personContains(*users.at(i), query))
        {
            result.add(users.at(i));
        }
    }
}

void SearchEngine::findPosts(const PostManager& posts, const std::string& query, List<Post*>& result)
{
    if (TextParser::isBlank(query))
    {
        return;
    }
    if (query[0] == '#')
    {
        findTag(posts, query.substr(1), result);
        return;
    }
    for (int i = 0; i < posts.count(); i++)
    {
        Post* post = posts.at(i);
        if (TextParser::containsIgnoreCase(post->getCaption(), query) || TextParser::containsIgnoreCase(post->getPreview(), query))
        {
            result.add(post);
        }
    }
    sortNewestFirst(result);
}

void SearchEngine::findTag(const PostManager& posts, const std::string& tag, List<Post*>& result)
{
    if (TextParser::isBlank(tag))
    {
        return;
    }
    posts.collectByTag(tag, result);
    sortNewestFirst(result);
}