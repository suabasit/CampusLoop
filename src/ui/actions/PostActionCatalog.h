#pragma once
#include "core/List.h"
#include "ui/actions/PostAction.h"

class PostActionCatalog
{
public:
    static void collectAllowed(const AppContext& app, const Post& post, List<const PostAction*>& result);
};
