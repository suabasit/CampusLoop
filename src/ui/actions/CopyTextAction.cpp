#include "ui/actions/CopyTextAction.h"
#include "ui/screens/ScreenManager.h"
#include "raylib.h"

std::string CopyTextAction::label() const
{
    return "Copy text";
}

bool CopyTextAction::allowedFor(const AppContext& app, const Post& post) const
{
    return !post.getCaption().empty();
}

void CopyTextAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    Post* post = app.posts.findById(postId);
    if (post == nullptr)
    {
        nav.say("That post no longer exists");
        return;
    }
    SetClipboardText(post->getCaption().c_str());
    nav.say("Text copied");
}
