#pragma once
#include "core/List.h"

class Session
{
private:
    List<int> openIds;
    int currentId;

public:
    Session();

    void signIn(int accountId);
    void signOut();
    void switchTo(int accountId);

    bool isSignedIn() const;
    int getCurrentId() const;
    int openCount() const;
    int getOpenId(int index) const;
    bool isOpen(int accountId) const;
    void forget(int accountId);
};