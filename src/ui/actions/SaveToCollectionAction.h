#pragma once
#include "ui/actions/PostAction.h"

class SaveToCollectionAction : public PostAction
{
public:
    std::string label() const override;
    bool allowedFor(const AppContext& app, const Post& post) const override;
    void run(AppContext& app, ScreenManager& nav, int postId) const override;
};
