#include "services/SearchHistory.h"
#include "core/TextParser.h"

SearchHistory::SearchHistory()
{
}

int SearchHistory::getLimit()
{
    return limit;
}

int SearchHistory::indexOf(int userId, const std::string& term) const
{
    std::string wanted = TextParser::toLower(term);
    for (int i = 0; i < terms.count(); i++)
    {
        if (owners[i] == userId && TextParser::toLower(terms[i]) == wanted)
        {
            return i;
        }
    }
    return -1;
}

int SearchHistory::countFor(int userId) const
{
    int total = 0;
    for (int i = 0; i < owners.count(); i++)
    {
        if (owners[i] == userId)
        {
            total++;
        }
    }
    return total;
}

int SearchHistory::oldestIndexFor(int userId) const
{
    for (int i = 0; i < owners.count(); i++)
    {
        if (owners[i] == userId)
        {
            return i;
        }
    }
    return -1;
}

void SearchHistory::add(int userId, const std::string& term)
{
    if (userId <= 0 || TextParser::isBlank(term))
    {
        return;
    }
    std::string cleaned = term;
    if (cleaned.length() > 40)
    {
        cleaned = cleaned.substr(0, 40);
    }

    int existing = indexOf(userId, cleaned);
    if (existing != -1)
    {
        owners.removeAt(existing);
        terms.removeAt(existing);
    }
    while (countFor(userId) >= limit)
    {
        int oldest = oldestIndexFor(userId);
        owners.removeAt(oldest);
        terms.removeAt(oldest);
    }
    owners.add(userId);
    terms.add(cleaned);
}

bool SearchHistory::remove(int userId, const std::string& term)
{
    int index = indexOf(userId, term);
    if (index == -1)
    {
        return false;
    }
    owners.removeAt(index);
    terms.removeAt(index);
    return true;
}

void SearchHistory::clearAll(int userId)
{
    for (int i = owners.count() - 1; i >= 0; i--)
    {
        if (owners[i] == userId)
        {
            owners.removeAt(i);
            terms.removeAt(i);
        }
    }
}

void SearchHistory::collect(int userId, List<std::string>& result) const
{
    for (int i = terms.count() - 1; i >= 0; i--)
    {
        if (owners[i] == userId)
        {
            result.add(terms[i]);
        }
    }
}