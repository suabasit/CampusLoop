#include "ui/actions/PinPostAction.h"
#include "ui/screens/ScreenManager.h"

std::string PinPostAction::label() const
{
    return "Pin to profile";
}

bool PinPostAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() != app.currentId())
    {
        return false;
    }
    if (app.posts.isArchived(post.getId()))
    {
        return false;
    }
    return !app.posts.isPinned(post.getId());
}

void PinPostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.pinPost(app.currentId(), postId);
    nav.say("Pinned to your profile");
}
