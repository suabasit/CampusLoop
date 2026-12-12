#include "ui/actions/ReportPostAction.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ReportPostScreen.h"

std::string ReportPostAction::label() const
{
    return "Report post";
}

bool ReportPostAction::allowedFor(const AppContext& app, const Post& post) const
{
    return post.getAuthorId() != app.currentId();
}

void ReportPostAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    nav.push(new ReportPostScreen(app, postId, 1));
}
