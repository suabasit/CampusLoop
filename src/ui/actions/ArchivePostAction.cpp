#include "ui/actions/ArchivePostAction.h"
#include "ui/screens/ScreenManager.h"

std::string ArchivePostAction::label() const
{
    return "Archive post";
}

bool ArchivePostAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() != app.currentId())
    {
        return false;
    }
    return !app.posts.isArchived(post.getId());
}

void ArchivePostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.archivePost(app.currentId(), postId);
    nav.say("Archived. Find it in Settings, Archived posts");
}
