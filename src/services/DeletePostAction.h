#pragma once
#include "core/UndoableAction.h"
#include "core/List.h"
#include "core/EventBus.h"
#include "models/Post.h"
#include "models/Comment.h"
#include "services/PostManager.h"
#include "services/NotificationManager.h"
#include "services/ImageStore.h"

class DeletePostAction : public UndoableAction
{
private:
    PostManager& posts;
    NotificationManager& notes;
    ImageStore& images;
    EventBus& bus;
    Post* post;
    List<Comment*> comments;
    int postId;
    int actorId;
    bool owned;

    DeletePostAction(const DeletePostAction& other) = delete;
    DeletePostAction& operator=(const DeletePostAction& other) = delete;

public:
    DeletePostAction(PostManager& postManager, NotificationManager& notificationManager, ImageStore& imageStore, EventBus& eventBus, Post* detachedPost, const List<Comment*>& detachedComments, int actor);
    ~DeletePostAction();

    void undo() override;
    void commit() override;
    std::string describe() const override;
};