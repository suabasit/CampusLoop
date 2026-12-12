#include "services/UndoManager.h"

UndoManager::UndoManager()
    : pending(nullptr)
{
}

UndoManager::~UndoManager()
{
    try
    {
        finishNow();
    }
    catch (...)
    {
    }
}

void UndoManager::schedule(UndoableAction* action, int seconds)
{
    if (action == nullptr)
    {
        return;
    }
    finishNow();
    pending = action;
    deadline = Time::now() + seconds;
}

bool UndoManager::hasPending() const
{
    return pending != nullptr;
}

int UndoManager::secondsLeft() const
{
    if (pending == nullptr)
    {
        return 0;
    }
    long long left = deadline - Time::now();
    if (left < 0)
    {
        return 0;
    }
    return static_cast<int>(left);
}

std::string UndoManager::pendingText() const
{
    if (pending == nullptr)
    {
        return "";
    }
    return pending->describe();
}

bool UndoManager::undo()
{
    if (pending == nullptr)
    {
        return false;
    }
    UndoableAction* action = pending;
    pending = nullptr;
    try
    {
        action->undo();
    }
    catch (...)
    {
        delete action;
        throw;
    }
    delete action;
    return true;
}

void UndoManager::tick()
{
    if (pending != nullptr && Time::now() >= deadline)
    {
        finishNow();
    }
}

void UndoManager::finishNow()
{
    if (pending == nullptr)
    {
        return;
    }
    UndoableAction* action = pending;
    pending = nullptr;
    try
    {
        action->commit();
    }
    catch (...)
    {
        delete action;
        throw;
    }
    delete action;
}