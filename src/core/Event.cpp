#include "core/Event.h"

namespace
{
    const int kindTotal = 20;

    const char* kindNames[kindTotal + 1] =
    {
        "Unknown", "Login", "Logout", "SignUp", "PostCreated", "PostDeleted",
        "Like", "Comment", "Follow", "FollowRequest", "FollowAccepted",
        "Share", "Notice", "Message", "AccountDeleted", "InboxChanged", "Group", "Report", "UsageReminder", "StoryPosted", "StoryReply"
    };
}

Event::Event(EventKind eventKind, int actor, int targetUser, int target, const std::string& detail)
    : kind(eventKind), actorId(actor), targetUserId(targetUser), targetId(target), text(detail)
{
}

EventKind Event::getKind() const
{
    return kind;
}

int Event::getActorId() const
{
    return actorId;
}

int Event::getTargetUserId() const
{
    return targetUserId;
}

int Event::getTargetId() const
{
    return targetId;
}

const std::string& Event::getText() const
{
    return text;
}

std::string Event::kindName() const
{
    int value = static_cast<int>(kind);
    if (value < 1 || value > kindTotal)
    {
        return "Unknown";
    }
    return kindNames[value];
}