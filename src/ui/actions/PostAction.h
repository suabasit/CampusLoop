#pragma once
#include <string>
#include "ui/AppContext.h"
#include "models/Post.h"

class ScreenManager;

class PostAction
{
public:
    virtual ~PostAction();

    virtual std::string label() const = 0;
    virtual bool isDanger() const;
    virtual bool allowedFor(const AppContext& app, const Post& post) const = 0;
    virtual void run(AppContext& app, ScreenManager& nav, int postId) const = 0;
};
