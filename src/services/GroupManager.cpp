#include "services/GroupManager.h"
#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char groupTag = 1;
    const unsigned char collectionTag = 2;
}

GroupManager::GroupManager()
    : changed(false), savedChanges(0)
{
}

GroupManager::~GroupManager()
{
    clearAll();
}

void GroupManager::clearAll()
{
    for (int i = 0; i < groups.count(); i++)
    {
        delete groups[i];
    }
    groups.clear();
    for (int i = 0; i < collections.count(); i++)
    {
        delete collections[i];
    }
    collections.clear();
}

void GroupManager::load()
{
    clearAll();
    changed = false;
    if (!FileManager::exists("groups.dat"))
    {
        return;
    }

    std::string bytes = FileManager::readData("groups.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open groups.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("groups.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag == collectionTag)
        {
            Collection* collection = new Collection();
            try
            {
                std::istringstream stream(block, std::ios::binary);
                collection->read(stream);
            }
            catch (...)
            {
                delete collection;
                throw;
            }
            collections.add(collection);
            continue;
        }
        if (tag != groupTag)
        {
            throw FileException("groups.dat contains an unknown record");
        }
        Group* group = new Group();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            group->read(stream);
        }
        catch (...)
        {
            delete group;
            throw;
        }
        groups.add(group);
    }
}

void GroupManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("groups.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open groups.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, groups.count() + collections.count());
    for (int i = 0; i < groups.count(); i++)
    {
        BinaryIO::writeRecord(out, groupTag, *groups[i]);
    }
    for (int i = 0; i < collections.count(); i++)
    {
        BinaryIO::writeRecord(out, collectionTag, *collections[i]);
    }
    out.close();
    FileManager::commit("groups.dat");
    changed = false;
}

void GroupManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void GroupManager::markChanged()
{
    changed = true;
}

int GroupManager::count() const
{
    return groups.count();
}

Group* GroupManager::at(int index) const
{
    return groups[index];
}

Group* GroupManager::findById(int id) const
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getId() == id)
        {
            return groups[i];
        }
    }
    return nullptr;
}

Group* GroupManager::societyGroupFor(int accountId, const std::string& name)
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getKind() == GroupSociety && groups[i]->getOwnerId() == accountId)
        {
            return groups[i];
        }
    }
    Group* group = new Group(GroupSociety, name, "", accountId);
    groups.add(group);
    changed = true;
    return group;
}

Group* GroupManager::createStudy(int ownerId, const std::string& name, const std::string& about)
{
    Group* group = new Group(GroupStudy, name, about, ownerId);
    groups.add(group);
    changed = true;
    return group;
}

bool GroupManager::remove(int id)
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getId() == id)
        {
            delete groups[i];
            groups.removeAt(i);
            changed = true;
            return true;
        }
    }
    return false;
}

Group* GroupManager::groupOfPost(int postId) const
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->hasPost(postId))
        {
            return groups[i];
        }
    }
    return nullptr;
}

void GroupManager::collectFor(int userId, GroupKind kind, List<Group*>& result) const
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getKind() == kind && groups[i]->isMember(userId))
        {
            result.add(groups[i]);
        }
    }
}

void GroupManager::collectOwnedIds(int userId, List<int>& result) const
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getOwnerId() == userId)
        {
            result.add(groups[i]->getId());
        }
    }
}

void GroupManager::removeUser(int userId)
{
    for (int i = 0; i < groups.count(); i++)
    {
        if (groups[i]->getOwnerId() != userId && groups[i]->isMember(userId))
        {
            groups[i]->removeMember(userId);
            changed = true;
        }
    }
    for (int i = collections.count() - 1; i >= 0; i--)
    {
        if (collections[i]->getOwnerId() == userId)
        {
            delete collections[i];
            collections.removeAt(i);
            changed = true;
            savedChanges++;
        }
    }
}

void GroupManager::pruneMissingPosts(const PostManager& posts)
{
    for (int i = 0; i < groups.count(); i++)
    {
        for (int j = groups[i]->postCount() - 1; j >= 0; j--)
        {
            int postId = groups[i]->postIdAt(j);
            if (posts.findById(postId) == nullptr)
            {
                groups[i]->removePost(postId);
                changed = true;
            }
        }
    }
    for (int i = 0; i < collections.count(); i++)
    {
        for (int j = collections[i]->postCount() - 1; j >= 0; j--)
        {
            int postId = collections[i]->postIdAt(j);
            if (posts.findById(postId) == nullptr)
            {
                collections[i]->removePost(postId);
                changed = true;
                savedChanges++;
            }
        }
    }
}

int GroupManager::savedVersion() const
{
    return savedChanges;
}

Collection* GroupManager::findCollection(int id) const
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getId() == id)
        {
            return collections[i];
        }
    }
    return nullptr;
}

Collection* GroupManager::mainListFor(int userId)
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == userId && collections[i]->isMainList())
        {
            return collections[i];
        }
    }
    Collection* list = new Collection(userId, "All saved", true);
    collections.add(list);
    changed = true;
    savedChanges++;
    return list;
}

Collection* GroupManager::createCollection(int ownerId, const std::string& name)
{
    std::string wanted = TextParser::toLower(name);
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == ownerId && TextParser::toLower(collections[i]->getName()) == wanted)
        {
            throw ValidationException("You already have a collection with that name");
        }
    }
    mainListFor(ownerId);
    Collection* collection = new Collection(ownerId, name, false);
    collections.add(collection);
    changed = true;
    savedChanges++;
    return collection;
}

bool GroupManager::removeCollection(int id)
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getId() == id)
        {
            delete collections[i];
            collections.removeAt(i);
            changed = true;
            savedChanges++;
            return true;
        }
    }
    return false;
}

void GroupManager::collectCollections(int userId, List<Collection*>& result) const
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == userId && collections[i]->isMainList())
        {
            result.add(collections[i]);
        }
    }
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == userId && !collections[i]->isMainList())
        {
            result.add(collections[i]);
        }
    }
}

bool GroupManager::isSaved(int userId, int postId) const
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == userId && collections[i]->isMainList())
        {
            return collections[i]->hasPost(postId);
        }
    }
    return false;
}

void GroupManager::savePost(int userId, int postId)
{
    mainListFor(userId)->addPost(postId);
    changed = true;
    savedChanges++;
}

void GroupManager::addToCollection(int collectionId, int postId)
{
    Collection* collection = findCollection(collectionId);
    if (collection == nullptr)
    {
        throw ValidationException("That collection no longer exists");
    }
    collection->addPost(postId);
    mainListFor(collection->getOwnerId())->addPost(postId);
    changed = true;
    savedChanges++;
}

void GroupManager::removeFromCollection(int collectionId, int postId)
{
    Collection* collection = findCollection(collectionId);
    if (collection == nullptr)
    {
        throw ValidationException("That collection no longer exists");
    }
    if (collection->isMainList())
    {
        unsaveEverywhere(collection->getOwnerId(), postId);
        return;
    }
    collection->removePost(postId);
    changed = true;
    savedChanges++;
}

void GroupManager::unsaveEverywhere(int userId, int postId)
{
    for (int i = 0; i < collections.count(); i++)
    {
        if (collections[i]->getOwnerId() == userId)
        {
            collections[i]->removePost(postId);
        }
    }
    changed = true;
    savedChanges++;
}