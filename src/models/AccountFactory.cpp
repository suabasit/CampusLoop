#include "models/AccountFactory.h"
#include "models/Student.h"
#include "models/Faculty.h"
#include "models/Society.h"
#include "models/Admin.h"
#include "models/Bot.h"
#include "models/PeerAccount.h"
#include "core/Exceptions.h"

Account* AccountFactory::create(unsigned char typeTag)
{
    if (typeTag == TypeStudent)
    {
        return new Student();
    }
    if (typeTag == TypeFaculty)
    {
        return new Faculty();
    }
    if (typeTag == TypeSociety)
    {
        return new Society();
    }
    if (typeTag == TypeAdmin)
    {
        return new Admin();
    }
    if (typeTag == TypeBot)
    {
        return new Bot();
    }
    if (typeTag == TypePeer)
    {
        return new PeerAccount();
    }
    throw FileException("Unknown account type in file");
}