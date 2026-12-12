#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/List.h"
#include "models/Role.h"

enum GroupKind
{
    GroupSociety = 1,
    GroupStudy = 2
};

class Group : public Serializable
{
private:
    static int nextId;

    int id;
    GroupKind kind;
    std::string name;
    std::string description;
    int ownerId;
    Time createdAt;
    List<int> memberIds;
    List<int> roleCodes;
    List<int> postIds;

    Group(const Group& other) = delete;
    Group& operator=(const Group& other) = delete;

    int memberIndex(int userId) const;

public:
    Group();
    Group(GroupKind groupKind, const std::string& groupName, const std::string& about, int owner);

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    GroupKind getKind() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    int getOwnerId() const;
    const Time& getCreatedAt() const;

    void setName(const std::string& value);
    void setDescription(const std::string& value);

    bool isMember(int userId) const;
    int roleOf(int userId) const;
    int joinedCount() const;
    int memberCount() const;
    int memberIdAt(int index) const;
    int roleAt(int index) const;

    void addMember(int userId);
    void removeMember(int userId);
    void setRole(int userId, int roleCode);

    void addPost(int postId);
    void removePost(int postId);
    bool hasPost(int postId) const;
    int postCount() const;
    int postIdAt(int index) const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};