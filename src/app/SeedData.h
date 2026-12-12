#pragma once
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ImageStore.h"
#include "services/StoryManager.h"
#include "services/InteractionService.h"

class SeedData
{
public:
    static void createIfEmpty(UserManager& users, PostManager& posts, ImageStore& images, StoryManager& stories, InteractionService& actions);
    static void createArtIfEmpty(ImageStore& images);
};
