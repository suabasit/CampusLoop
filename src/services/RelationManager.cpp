#include "services/RelationManager.h"
#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char relationTag = 1;
}

RelationManager::RelationManager()
    : changed(false)
{
}

RelationManager::~RelationManager()
{
    clearAll();
}

void RelationManager::clearAll()
{
    for (int i = 0; i < relations.count(); i++)
    {
        delete relations[i];
    }
    relations.clear();
}

int RelationManager::findIndex(int ownerId, int targetId, RelationKind kind) const
{
    for (int i = 0; i < relations.count(); i++)
    {
        if (relations[i]->getOwnerId() == ownerId && relations[i]->getTargetId() == targetId && relations[i]->getKind() == kind)
        {
            return i;
        }
    }
    return -1;
}

void RelationManager::load()
{
    clearAll();
    changed = false;
    if (!FileManager::exists("relations.dat"))
    {
        return;
    }

    std::string bytes = FileManager::readData("relations.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open relations.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("relations.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag != relationTag)
        {
            throw FileException("relations.dat contains an unknown record");
        }
        Relation* item = new Relation();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            item->read(stream);
        }
        catch (...)
        {
            delete item;
            throw;
        }
        relations.add(item);
    }
}

void RelationManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("relations.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open relations.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, relations.count());
    for (int i = 0; i < relations.count(); i++)
    {
        BinaryIO::writeRecord(out, relationTag, *relations[i]);
    }
    out.close();
    FileManager::commit("relations.dat");
    changed = false;
}

void RelationManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void RelationManager::markChanged()
{
    changed = true;
}

int RelationManager::count() const
{
    return relations.count();
}

void RelationManager::add(int ownerId, int targetId, RelationKind kind)
{
    if (ownerId == targetId)
    {
        throw ValidationException("You cannot do that to yourself");
    }
    if (findIndex(ownerId, targetId, kind) != -1)
    {
        throw ValidationException("You already did that");
    }
    relations.add(new Relation(ownerId, targetId, kind));
    changed = true;
}

bool RelationManager::remove(int ownerId, int targetId, RelationKind kind)
{
    int index = findIndex(ownerId, targetId, kind);
    if (index == -1)
    {
        return false;
    }
    delete relations[index];
    relations.removeAt(index);
    changed = true;
    return true;
}

bool RelationManager::has(int ownerId, int targetId, RelationKind kind) const
{
    return findIndex(ownerId, targetId, kind) != -1;
}

bool RelationManager::blockedBetween(int first, int second) const
{
    if (has(first, second, RelationBlock))
    {
        return true;
    }
    return has(second, first, RelationBlock);
}

void RelationManager::collectTargets(int ownerId, RelationKind kind, List<int>& result) const
{
    for (int i = 0; i < relations.count(); i++)
    {
        if (relations[i]->getOwnerId() == ownerId && relations[i]->getKind() == kind)
        {
            result.add(relations[i]->getTargetId());
        }
    }
}

void RelationManager::removeInvolving(int userId)
{
    for (int i = relations.count() - 1; i >= 0; i--)
    {
        if (relations[i]->getOwnerId() == userId || relations[i]->getTargetId() == userId)
        {
            delete relations[i];
            relations.removeAt(i);
            changed = true;
        }
    }
}