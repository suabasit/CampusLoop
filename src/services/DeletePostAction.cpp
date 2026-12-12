#include "services/DeletePostAction.h"
#include "core/Exceptions.h"

DeletePostAction::DeletePostAction(PostManager& postManager, NotificationManager& notificationManager, ImageStore& imageStore, EventBus& eventBus, Post* detachedPost, const List<Comment*>& detachedComments, int actor)
    : posts(postManager), notes(notificationManager), images(imageStore), bus(eventBus),
    post(detachedPost), comments(detachedComments), postId(0), actorId(actor), owned(true)
{
    if (detachedPost == nullptr)
    {
        throw ValidationException("There is no post to delete");
    }
    postId = detachedPost->getId();
}

DeletePostAction::~DeletePostAction()
{
    if (!owned)
    {
        return;
    }
    for (int i = 0; i < comments.count(); i++)
    {
        delete comments[i];
    }
    delete post;
}

void DeletePostAction::undo()
{
    if (!owned)
    {
        throw ValidationException("There is nothing to restore");
    }
    posts.reattachPost(post);
    for (int i = comments.count() - 1; i >= 0; i--)
    {
        posts.reattachComment(comments[i]);
    }
    comments.clear();
    post = nullptr;
    owned = false;
}

void DeletePostAction::commit()
{
    if (!owned)
    {
        return;
    }

    int authorId = post->getAuthorId();
    List<std::string> pictures;
    post->collectImages(pictures);

    notes.removeAboutPost(postId);

    for (int i = 0; i < comments.count(); i++)
    {
        delete comments[i];
    }
    comments.clear();
    delete post;
    post = nullptr;
    owned = false;

    for (int i = 0; i < pictures.count(); i++)
    {
        bool stillUsed = false;
        for (int j = 0; j < posts.count(); j++)
        {
            List<std::string> others;
            posts.at(j)->collectImages(others);
            if (others.contains(pictures[i]))
            {
                stillUsed = true;
            }
        }
        if (!stillUsed)
        {
            images.removeFile(pictures[i]);
        }
    }

    bus.publish(Event(EventPostDeleted, actorId, authorId, postId, ""));
}

std::string DeletePostAction::describe() const
{
    return "Post deleted";
}