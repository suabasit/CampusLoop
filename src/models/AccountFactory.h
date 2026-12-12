#pragma once
#include "models/Account.h"

class AccountFactory
{
public:
    static Account* create(unsigned char typeTag);
};