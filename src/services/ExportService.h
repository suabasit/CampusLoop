#pragma once
#include <string>
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/VisibilityService.h"

class ExportService
{
public:
    static std::string exportProfile(const UserManager& users, const PostManager& posts, const VisibilityService& rules, int userId);
};