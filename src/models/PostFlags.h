#pragma once
#include "core/Serializable.h"
#include "core/List.h"

class PostFlags : public Serializable
{
private:
    List<int> archived;
    List<int> pinned;
    List<int> drafts;
    List<int> releaseIds;
    List<long long> releaseTimes;
    List<int> capsuleMarks;

public:
    bool isArchived(int postId) const;
    bool isPinned(int postId) const;
    void setArchived(int postId, bool value);
    void setPinned(int postId, bool value);
    void forget(int postId);
    void clear();

    void clearStates();
    void addDraft(int postId);
    void addRelease(int postId, long long seconds, bool asCapsule);
    int draftCount() const;
    int draftAt(int index) const;
    int releaseCount() const;
    int releaseIdAt(int index) const;
    long long releaseTimeAt(int index) const;
    bool releaseIsCapsule(int index) const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
