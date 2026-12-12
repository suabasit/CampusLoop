#pragma once
#include "core/Serializable.h"
#include "core/List.h"

class Likeable : public Serializable
{
private:
    List<int> likers;

protected:
    void writeLikes(std::ostream& out) const;
    void readLikes(std::istream& in);

public:
    virtual ~Likeable();

    bool toggleLike(int userId);
    bool isLikedBy(int userId) const;
    int likeCount() const;
    int getLikerId(int index) const;
    void removeLikesBy(int userId);
};