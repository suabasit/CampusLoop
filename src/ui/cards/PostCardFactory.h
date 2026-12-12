#pragma once
#include "ui/cards/PostCard.h"

class PostCardFactory
{
public:
    static PostCard* create(AppContext& app, ScreenManager& nav, Post& post);
};