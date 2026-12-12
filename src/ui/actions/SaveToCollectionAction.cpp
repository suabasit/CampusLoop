#include "ui/actions/SaveToCollectionAction.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/CollectionPickerScreen.h"

std::string SaveToCollectionAction::label() const
{
    return "Save to collection";
}

bool SaveToCollectionAction::allowedFor(const AppContext& app, const Post& post) const
{
    return app.rules.canSeePost(app.currentId(), post);
}

void SaveToCollectionAction::run(AppContext& app, ScreenManager& nav, int postId) const
{
    nav.push(new CollectionPickerScreen(app, postId));
}
