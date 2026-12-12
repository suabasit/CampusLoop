#include "ui/actions/SharePostAction.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/SharePickerScreen.h"

std::string SharePostAction::label() const
{
    return "Share in chat";
}

bool SharePostAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (app.rules.isArchivedPost(post))
    {
        return false;
    }
    return app.rules.canSeePost(app.currentId(), post);
}

void SharePostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    nav.push(new SharePickerScreen(app, postId));
}
