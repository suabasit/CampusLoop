#include "core/Session.h"
#include "core/Exceptions.h"

Session::Session()
    : currentId(0)
{
}

void Session::signIn(int accountId)
{
    if (!openIds.contains(accountId))
    {
        openIds.add(accountId);
    }
    currentId = accountId;
}

void Session::signOut()
{
    if (currentId == 0)
    {
        return;
    }
    forget(currentId);
}

void Session::switchTo(int accountId)
{
    if (!openIds.contains(accountId))
    {
        throw PermissionException("That account is not signed in");
    }
    currentId = accountId;
}

bool Session::isSignedIn() const
{
    return currentId != 0;
}

int Session::getCurrentId() const
{
    return currentId;
}

int Session::openCount() const
{
    return openIds.count();
}

int Session::getOpenId(int index) const
{
    return openIds[index];
}

bool Session::isOpen(int accountId) const
{
    return openIds.contains(accountId);
}

void Session::forget(int accountId)
{
    openIds.removeItem(accountId);
    if (currentId == accountId)
    {
        if (openIds.count() > 0)
        {
            currentId = openIds[openIds.count() - 1];
        }
        else
        {
            currentId = 0;
        }
    }
}