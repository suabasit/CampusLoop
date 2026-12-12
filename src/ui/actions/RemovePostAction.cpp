#include "ui/actions/RemovePostAction.h"
#include "ui/screens/ScreenManager.h"

std::string RemovePostAction::label() const
{
    return "Delete post";
}

bool RemovePostAction::isDanger() const
{
    return true;
}

bool RemovePostAction::allowedFor(const AppContext& app, const Post& post) const
{
    return app.actions.canDelete(app.currentId(), post);
}

void RemovePostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.deletePost(app.currentId(), postId);
}
