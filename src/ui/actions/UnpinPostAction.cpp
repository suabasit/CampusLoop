#include "ui/actions/UnpinPostAction.h"
#include "ui/screens/ScreenManager.h"

std::string UnpinPostAction::label() const
{
    return "Unpin from profile";
}

bool UnpinPostAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() != app.currentId())
    {
        return false;
    }
    return app.posts.isPinned(post.getId());
}

void UnpinPostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.unpinPost(app.currentId(), postId);
    nav.say("Unpinned");
}
