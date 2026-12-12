#pragma once
#include <string>
#include "core/Time.h"
#include "core/UndoableAction.h"

class UndoManager
{
private:
    UndoableAction* pending;
    Time deadline;

    UndoManager(const UndoManager& other) = delete;
    UndoManager& operator=(const UndoManager& other) = delete;

public:
    UndoManager();
    ~UndoManager();

    void schedule(UndoableAction* action, int seconds);
    bool hasPending() const;
    int secondsLeft() const;
    std::string pendingText() const;
    bool undo();
    void tick();
    void finishNow();
};