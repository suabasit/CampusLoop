#pragma once
#include "core/Serializable.h"
#include "core/Time.h"

enum FollowStatus
{
    FollowPending = 0,
    FollowAccepted = 1,
    FollowDeclined = 2
};

class Follow : public Serializable
{
private:
    int followerId;
    int followeeId;
    FollowStatus status;
    Time createdAt;

public:
    Follow();
    Follow(int follower, int followee, bool needsApproval);

    int getFollowerId() const;
    int getFolloweeId() const;
    FollowStatus getStatus() const;
    const Time& getCreatedAt() const;

    bool isPending() const;
    bool isAccepted() const;
    bool isDeclined() const;

    void accept();
    void decline();

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};