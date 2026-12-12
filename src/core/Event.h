#pragma once
#include <string>

enum EventKind
{
    EventLogin = 1,
    EventLogout,
    EventSignUp,
    EventPostCreated,
    EventPostDeleted,
    EventLike,
    EventComment,
    EventFollow,
    EventFollowRequest,
    EventFollowAccepted,
    EventShare,
    EventNotice,
    EventMessage,
    EventAccountDeleted,
    EventInboxChanged,
    EventGroup,
    EventReport,
    EventUsageReminder,
    EventStoryPosted,
    EventStoryReply
};

class Event
{
private:
    EventKind kind;
    int actorId;
    int targetUserId;
    int targetId;
    std::string text;

public:
    Event(EventKind eventKind, int actor, int targetUser, int target, const std::string& detail);

    EventKind getKind() const;
    int getActorId() const;
    int getTargetUserId() const;
    int getTargetId() const;
    const std::string& getText() const;
    std::string kindName() const;
};