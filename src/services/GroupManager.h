#pragma once
#include <string>
#include "core/List.h"
#include "models/Group.h"
#include "models/Collection.h"
#include "services/PostManager.h"

class GroupManager
{
private:
    List<Group*> groups;
    List<Collection*> collections;
    bool changed;
    int savedChanges;

    GroupManager(const GroupManager& other) = delete;
    GroupManager& operator=(const GroupManager& other) = delete;

    void clearAll();

public:
    GroupManager();
    ~GroupManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();

    int count() const;
    Group* at(int index) const;
    Group* findById(int id) const;
    Group* societyGroupFor(int accountId, const std::string& name);
    Group* createStudy(int ownerId, const std::string& name, const std::string& about);
    bool remove(int id);
    Group* groupOfPost(int postId) const;

    void collectFor(int userId, GroupKind kind, List<Group*>& result) const;
    void collectOwnedIds(int userId, List<int>& result) const;
    void removeUser(int userId);
    void pruneMissingPosts(const PostManager& posts);

    int savedVersion() const;
    Collection* findCollection(int id) const;
    Collection* mainListFor(int userId);
    Collection* createCollection(int ownerId, const std::string& name);
    bool removeCollection(int id);
    void collectCollections(int userId, List<Collection*>& result) const;
    bool isSaved(int userId, int postId) const;
    void savePost(int userId, int postId);
    void addToCollection(int collectionId, int postId);
    void removeFromCollection(int collectionId, int postId);
    void unsaveEverywhere(int userId, int postId);
};