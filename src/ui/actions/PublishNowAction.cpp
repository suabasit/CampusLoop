#include "ui/actions/PublishNowAction.h"
#include "ui/screens/ScreenManager.h"
#include "core/Time.h"
#include "models/Post.h"

std::string PublishNowAction::label() const
{
    return "Publish now";
}

bool PublishNowAction::allowedFor(const AppContext& app, const Post& post) const
{
    if (post.getAuthorId() != app.currentId())
    {
        return false;
    }
    return !post.isLiveAt(Time::now());
}

void PublishNowAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    app.actions.publishNow(app.currentId(), postId);
    nav.say("Published");
}
