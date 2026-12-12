#pragma once
#include "core/List.h"
#include "models/Relation.h"

class RelationManager
{
private:
    List<Relation*> relations;
    bool changed;

    RelationManager(const RelationManager& other) = delete;
    RelationManager& operator=(const RelationManager& other) = delete;

    void clearAll();
    int findIndex(int ownerId, int targetId, RelationKind kind) const;

public:
    RelationManager();
    ~RelationManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();

    int count() const;
    void add(int ownerId, int targetId, RelationKind kind);
    bool remove(int ownerId, int targetId, RelationKind kind);
    bool has(int ownerId, int targetId, RelationKind kind) const;
    bool blockedBetween(int first, int second) const;
    void collectTargets(int ownerId, RelationKind kind, List<int>& result) const;
    void removeInvolving(int userId);
};