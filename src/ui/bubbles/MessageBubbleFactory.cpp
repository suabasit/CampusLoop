#include "ui/bubbles/MessageBubbleFactory.h"
#include "ui/bubbles/TextBubble.h"
#include "ui/bubbles/PhotoBubble.h"
#include "ui/bubbles/SharedPostBubble.h"
#include "ui/bubbles/StoryReplyBubble.h"
#include "core/Exceptions.h"

MessageBubble* MessageBubbleFactory::create(AppContext& app, const Message& message)
{
    unsigned char tag = message.getTypeTag();
    if (tag == MessageTypeText)
    {
        return new TextBubble(app, message.getChatId(), message.getId());
    }
    if (tag == MessageTypePhoto)
    {
        return new PhotoBubble(app, message.getChatId(), message.getId());
    }
    if (tag == MessageTypeSharedPost)
    {
        return new SharedPostBubble(app, message.getChatId(), message.getId());
    }
    if (tag == MessageTypeStoryReply)
    {
        return new StoryReplyBubble(app, message.getChatId(), message.getId());
    }
    throw ValidationException("There is no bubble for this kind of message");
}