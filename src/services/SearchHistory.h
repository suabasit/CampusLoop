#pragma once
#include <string>
#include "core/List.h"

class SearchHistory
{
private:
    static constexpr int limit = 8;

    List<int> owners;
    List<std::string> terms;

    SearchHistory(const SearchHistory& other) = delete;
    SearchHistory& operator=(const SearchHistory& other) = delete;

    int indexOf(int userId, const std::string& term) const;
    int countFor(int userId) const;
    int oldestIndexFor(int userId) const;

public:
    SearchHistory();

    static int getLimit();

    void add(int userId, const std::string& term);
    bool remove(int userId, const std::string& term);
    void clearAll(int userId);
    void collect(int userId, List<std::string>& result) const;
};