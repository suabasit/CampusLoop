#pragma once
#include <string>
#include "ui/AppContext.h"

class ScreenManager;

class FollowHelper
{
public:
    static bool isActive(AppContext& app, int targetId);
    static std::string labelFor(AppContext& app, int targetId);
    static void toggle(AppContext& app, ScreenManager& nav, int targetId);
};