#include "ui/actions/ViewAuthorAction.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"

std::string ViewAuthorAction::label() const
{
    return "View profile";
}

bool ViewAuthorAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() == app.currentId())
    {
        return false;
    }
    return app.users.findById(post.getAuthorId()) != nullptr;
}

void ViewAuthorAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    Post* post = app.posts.findById(postId);
    if (post == nullptr)
    {
        nav.say("That post no longer exists");
        return;
    }
    Links::openProfile(app, nav, post->getAuthorId());
}
