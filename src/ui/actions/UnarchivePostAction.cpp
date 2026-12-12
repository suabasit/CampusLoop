#include "ui/actions/UnarchivePostAction.h"
#include "ui/screens/ScreenManager.h"

std::string UnarchivePostAction::label() const
{
    return "Unarchive post";
}

bool UnarchivePostAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() != app.currentId())
    {
        return false;
    }
    return app.posts.isArchived(post.getId());
}

void UnarchivePostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.unarchivePost(app.currentId(), postId);
    nav.say("Back on your profile");
}
