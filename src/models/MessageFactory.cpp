#include "models/MessageFactory.h"
#include "models/TextMessage.h"
#include "models/PhotoMessage.h"
#include "models/SharedPostMessage.h"
#include "models/StoryReplyMessage.h"
#include "core/Exceptions.h"

Message* MessageFactory::createEmpty(unsigned char typeTag)
{
    if (typeTag == MessageTypeText)
    {
        return new TextMessage();
    }
    if (typeTag == MessageTypePhoto)
    {
        return new PhotoMessage();
    }
    if (typeTag == MessageTypeSharedPost)
    {
        return new SharedPostMessage();
    }
    if (typeTag == MessageTypeStoryReply)
    {
        return new StoryReplyMessage();
    }
    throw FileException("Unknown message type in file");
}
