#include "ui/actions/EditPostAction.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ManagePostScreen.h"

std::string EditPostAction::label() const
{
    return "Edit post";
}

bool EditPostAction::allowedFor(const AppContext& app, const Post& post) const
{
    return post.getAuthorId() == app.currentId();
}

void EditPostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    nav.push(new ManagePostScreen(app, postId));
}
