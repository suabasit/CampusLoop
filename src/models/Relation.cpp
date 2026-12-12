#include "models/Relation.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

Relation::Relation()
    : ownerId(0), targetId(0), kind(RelationBlock)
{
}

Relation::Relation(int owner, int target, RelationKind relationKind)
    : ownerId(owner), targetId(target), kind(relationKind)
{
    if (owner <= 0 || target <= 0)
    {
        throw ValidationException("A relation needs two accounts");
    }
    if (owner == target)
    {
        throw ValidationException("You cannot do that to yourself");
    }
}

int Relation::getOwnerId() const
{
    return ownerId;
}

int Relation::getTargetId() const
{
    return targetId;
}

RelationKind Relation::getKind() const
{
    return kind;
}

void Relation::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, ownerId);
    BinaryIO::writeInt(out, targetId);
    BinaryIO::writeByte(out, static_cast<unsigned char>(kind));
}

void Relation::read(std::istream& in)
{
    ownerId = BinaryIO::readInt(in);
    targetId = BinaryIO::readInt(in);
    unsigned char code = BinaryIO::readByte(in);
    if (code == RelationBlock)
    {
        kind = RelationBlock;
    }
    else if (code == RelationMute)
    {
        kind = RelationMute;
    }
    else if (code == RelationRestrict)
    {
        kind = RelationRestrict;
    }
    else
    {
        throw FileException("A relation kind in the file is damaged");
    }
}