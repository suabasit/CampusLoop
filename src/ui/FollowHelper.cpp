#include "ui/FollowHelper.h"
#include "ui/screens/ScreenManager.h"
#include "core/Exceptions.h"

bool FollowHelper::isActive(AppContext& app, int targetId)
{
    int me = app.currentId();
    if (app.users.isFollowing(me, targetId))
    {
        return true;
    }
    return app.users.hasPendingRequest(me, targetId);
}

std::string FollowHelper::labelFor(AppContext& app, int targetId)
{
    int me = app.currentId();
    if (app.users.isFollowing(me, targetId))
    {
        return "Following";
    }
    if (app.users.hasPendingRequest(me, targetId))
    {
        return "Requested";
    }
    return "Follow";
}

void FollowHelper::toggle(AppContext& app, ScreenManager& nav, int targetId)
{
    int me = app.currentId();
    try
    {
        if (isActive(app, targetId))
        {
            app.actions.unfollow(me, targetId);
            return;
        }
        FollowStatus status = app.actions.follow(me, targetId);
        if (status == FollowPending)
        {
            nav.say("Follow request sent");
        }
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}