#pragma once
#include <string>
#include "core/List.h"
#include "services/UserManager.h"
#include "services/PostManager.h"

class SearchEngine
{
private:
    static void sortNewestFirst(List<Post*>& list);

public:
    static void findPeople(const UserManager& users, const std::string& query, List<Account*>& result);
    static void findPosts(const PostManager& posts, const std::string& query, List<Post*>& result);
    static void findTag(const PostManager& posts, const std::string& tag, List<Post*>& result);
};