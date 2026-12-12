#pragma once
#include "ui/actions/PostAction.h"

class RemovePostAction : public PostAction
{
public:
    std::string label() const override;
    bool isDanger() const override;
    bool allowedFor(const AppContext& app, const Post& post) const override;
    void run(AppContext& app, ScreenManager& nav, int postId) const override;
};
