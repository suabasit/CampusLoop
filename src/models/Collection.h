#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/List.h"

class Collection : public Serializable
{
private:
    static int nextId;

    int id;
    int ownerId;
    std::string name;
    bool mainList;
    List<int> postIds;

    Collection(const Collection& other) = delete;
    Collection& operator=(const Collection& other) = delete;

public:
    Collection();
    Collection(int owner, const std::string& collectionName, bool isMainList);

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getOwnerId() const;
    const std::string& getName() const;
    bool isMainList() const;
    void setName(const std::string& value);

    bool hasPost(int postId) const;
    void addPost(int postId);
    bool removePost(int postId);
    int postCount() const;
    int postIdAt(int index) const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
