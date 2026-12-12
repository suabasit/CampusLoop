#pragma once
#include <string>
#include "ui/AppContext.h"

class ScreenManager;

class Links
{
public:
    static void openPost(AppContext& app, ScreenManager& nav, int postId);
    static void openProfile(AppContext& app, ScreenManager& nav, int userId);
    static void openTag(AppContext& app, ScreenManager& nav, const std::string& tag);
    static void openToken(AppContext& app, ScreenManager& nav, const std::string& token);
    static void openChat(AppContext& app, ScreenManager& nav, int otherId);
    static void openCampus(AppContext& app, ScreenManager& nav);
    static void openGroup(AppContext& app, ScreenManager& nav, int groupId);
};