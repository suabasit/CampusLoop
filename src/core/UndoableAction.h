#pragma once
#include <string>

class UndoableAction
{
public:
    virtual ~UndoableAction() = default;
    virtual void undo() = 0;
    virtual void commit() = 0;
    virtual std::string describe() const = 0;
};