#pragma once
#include "core/Serializable.h"

enum RelationKind
{
    RelationBlock = 1,
    RelationMute = 2,
    RelationRestrict = 3
};

class Relation : public Serializable
{
private:
    int ownerId;
    int targetId;
    RelationKind kind;

public:
    Relation();
    Relation(int owner, int target, RelationKind relationKind);

    int getOwnerId() const;
    int getTargetId() const;
    RelationKind getKind() const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};