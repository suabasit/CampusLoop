#pragma once
#include "models/Message.h"

class MessageFactory
{
public:
    static Message* createEmpty(unsigned char typeTag);
};