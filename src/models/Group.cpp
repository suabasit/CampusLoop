#include "models/Group.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

int Group::nextId = 1;

Group::Group()
    : id(0), kind(GroupStudy), name(""), description(""), ownerId(0), createdAt(Time::now())
{
}

Group::Group(GroupKind groupKind, const std::string& groupName, const std::string& about, int owner)
    : id(0), kind(groupKind), name(""), description(""), ownerId(owner), createdAt(Time::now())
{
    if (owner <= 0)
    {
        throw ValidationException("A group needs an owner");
    }
    setName(groupName);
    setDescription(about);
    id = nextId;
    nextId++;
}

int Group::peekNextId()
{
    return nextId;
}

void Group::setNextId(int value)
{
    if (value > nextId)
    {
        nextId = value;
    }
}

int Group::getId() const
{
    return id;
}

GroupKind Group::getKind() const
{
    return kind;
}

const std::string& Group::getName() const
{
    return name;
}

const std::string& Group::getDescription() const
{
    return description;
}

int Group::getOwnerId() const
{
    return ownerId;
}

const Time& Group::getCreatedAt() const
{
    return createdAt;
}

void Group::setName(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A group needs a name");
    }
    if (value.length() > 40)
    {
        throw ValidationException("Group name must be at most 40 characters");
    }
    name = value;
}

void Group::setDescription(const std::string& value)
{
    if (value.length() > 200)
    {
        throw ValidationException("Group description is too long");
    }
    description = value;
}

int Group::memberIndex(int userId) const
{
    return memberIds.indexOf(userId);
}

bool Group::isMember(int userId) const
{
    if (userId == ownerId)
    {
        return true;
    }
    return memberIndex(userId) != -1;
}

int Group::roleOf(int userId) const
{
    if (userId == ownerId)
    {
        return RoleCodeOwner;
    }
    int index = memberIndex(userId);
    if (index == -1)
    {
        return -1;
    }
    return roleCodes[index];
}

int Group::joinedCount() const
{
    return memberIds.count();
}

int Group::memberCount() const
{
    return memberIds.count() + 1;
}

int Group::memberIdAt(int index) const
{
    if (index == 0)
    {
        return ownerId;
    }
    return memberIds[index - 1];
}

int Group::roleAt(int index) const
{
    if (index == 0)
    {
        return RoleCodeOwner;
    }
    return roleCodes[index - 1];
}

void Group::addMember(int userId)
{
    if (userId <= 0)
    {
        throw ValidationException("That account does not exist");
    }
    if (isMember(userId))
    {
        throw ValidationException("That person is already a member");
    }
    memberIds.add(userId);
    roleCodes.add(RoleCodeMember);
}

void Group::removeMember(int userId)
{
    if (userId == ownerId)
    {
        throw ValidationException("The owner cannot be removed");
    }
    int index = memberIndex(userId);
    if (index == -1)
    {
        throw ValidationException("That person is not a member");
    }
    memberIds.removeAt(index);
    roleCodes.removeAt(index);
}

void Group::setRole(int userId, int roleCode)
{
    if (roleCode != RoleCodeMember && roleCode != RoleCodeModerator)
    {
        throw ValidationException("That role cannot be given");
    }
    int index = memberIndex(userId);
    if (index == -1)
    {
        throw ValidationException("That person is not a member");
    }
    roleCodes[index] = roleCode;
}

void Group::addPost(int postId)
{
    if (!postIds.contains(postId))
    {
        postIds.add(postId);
    }
}

void Group::removePost(int postId)
{
    postIds.removeItem(postId);
}

bool Group::hasPost(int postId) const
{
    return postIds.contains(postId);
}

int Group::postCount() const
{
    return postIds.count();
}

int Group::postIdAt(int index) const
{
    return postIds[index];
}

void Group::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, id);
    BinaryIO::writeByte(out, static_cast<unsigned char>(kind));
    BinaryIO::writeString(out, name);
    BinaryIO::writeString(out, description);
    BinaryIO::writeInt(out, ownerId);
    BinaryIO::writeLong(out, createdAt.getSeconds());
    BinaryIO::writeInt(out, memberIds.count());
    for (int i = 0; i < memberIds.count(); i++)
    {
        BinaryIO::writeInt(out, memberIds[i]);
        BinaryIO::writeInt(out, roleCodes[i]);
    }
    BinaryIO::writeInt(out, postIds.count());
    for (int i = 0; i < postIds.count(); i++)
    {
        BinaryIO::writeInt(out, postIds[i]);
    }
}

void Group::read(std::istream& in)
{
    id = BinaryIO::readInt(in);
    unsigned char kindCode = BinaryIO::readByte(in);
    if (kindCode == GroupSociety)
    {
        kind = GroupSociety;
    }
    else if (kindCode == GroupStudy)
    {
        kind = GroupStudy;
    }
    else
    {
        throw FileException("A group kind in the file is damaged");
    }
    setName(BinaryIO::readString(in));
    setDescription(BinaryIO::readString(in));
    ownerId = BinaryIO::readInt(in);
    if (ownerId <= 0)
    {
        throw FileException("A group owner in the file is damaged");
    }
    createdAt = Time(BinaryIO::readLong(in));

    int memberTotal = BinaryIO::readInt(in);
    if (memberTotal < 0 || memberTotal > 100000)
    {
        throw FileException("The member list of a group is damaged");
    }
    memberIds.clear();
    roleCodes.clear();
    for (int i = 0; i < memberTotal; i++)
    {
        int member = BinaryIO::readInt(in);
        int code = BinaryIO::readInt(in);
        if (code != RoleCodeMember && code != RoleCodeModerator)
        {
            throw FileException("A member role in the file is damaged");
        }
        memberIds.add(member);
        roleCodes.add(code);
    }

    int postTotal = BinaryIO::readInt(in);
    if (postTotal < 0 || postTotal > 100000)
    {
        throw FileException("The post list of a group is damaged");
    }
    postIds.clear();
    for (int i = 0; i < postTotal; i++)
    {
        postIds.add(BinaryIO::readInt(in));
    }

    if (id >= nextId)
    {
        nextId = id + 1;
    }
}