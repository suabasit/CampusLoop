#include "services/DigestListener.h"
#include "services/CalmMode.h"

DigestListener::DigestListener(const Config& settings)
    : config(settings)
{
}

int DigestListener::slotFor(int userId)
{
    int index = users.indexOf(userId);
    if (index != -1)
    {
        return index;
    }
    users.add(userId);
    likes.add(0);
    comments.add(0);
    follows.add(0);
    messages.add(0);
    return users.count() - 1;
}

void DigestListener::onEvent(const Event& event)
{
    if (!CalmMode::isQuietNow(config))
    {
        return;
    }
    int target = event.getTargetUserId();
    if (target <= 0 || target == event.getActorId())
    {
        return;
    }
    EventKind kind = event.getKind();
    if (kind == EventLike)
    {
        int slot = slotFor(target);
        likes[slot] = likes[slot] + 1;
    }
    else if (kind == EventComment)
    {
        int slot = slotFor(target);
        comments[slot] = comments[slot] + 1;
    }
    else if (kind == EventFollow || kind == EventFollowRequest)
    {
        int slot = slotFor(target);
        follows[slot] = follows[slot] + 1;
    }
    else if (kind == EventMessage)
    {
        int slot = slotFor(target);
        messages[slot] = messages[slot] + 1;
    }
}

std::string DigestListener::part(int count, const std::string& one, const std::string& many)
{
    if (count == 1)
    {
        return "1 " + one;
    }
    return std::to_string(count) + " " + many;
}

bool DigestListener::takeDigest(int userId, std::string& text)
{
    if (CalmMode::isQuietNow(config))
    {
        return false;
    }
    int index = users.indexOf(userId);
    if (index == -1)
    {
        return false;
    }
    List<std::string> pieces;
    if (likes[index] > 0)
    {
        pieces.add(part(likes[index], "like", "likes"));
    }
    if (comments[index] > 0)
    {
        pieces.add(part(comments[index], "comment", "comments"));
    }
    if (follows[index] > 0)
    {
        pieces.add(part(follows[index], "new follower", "new followers"));
    }
    if (messages[index] > 0)
    {
        pieces.add(part(messages[index], "message", "messages"));
    }
    users.removeAt(index);
    likes.removeAt(index);
    comments.removeAt(index);
    follows.removeAt(index);
    messages.removeAt(index);
    if (pieces.isEmpty())
    {
        return false;
    }
    text = "While quiet hours were on you got ";
    for (int i = 0; i < pieces.count(); i++)
    {
        if (i > 0 && i == pieces.count() - 1)
        {
            text = text + " and ";
        }
        else if (i > 0)
        {
            text = text + ", ";
        }
        text = text + pieces[i];
    }
    text = text + ".";
    return true;
}
