#include "models/SharedPostMessage.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

SharedPostMessage::SharedPostMessage()
    : Message(), postId(0)
{
}

SharedPostMessage::SharedPostMessage(int chatId, int senderId, int sharedPostId)
    : Message(chatId, senderId), postId(sharedPostId)
{
    if (sharedPostId <= 0)
    {
        throw ValidationException("There is no post to share");
    }
}

int SharedPostMessage::getPostId() const
{
    return postId;
}

unsigned char SharedPostMessage::getTypeTag() const
{
    return MessageTypeSharedPost;
}

std::string SharedPostMessage::getPreview() const
{
    return "Shared a post";
}

void SharedPostMessage::write(std::ostream& out) const
{
    Message::write(out);
    BinaryIO::writeInt(out, postId);
}

void SharedPostMessage::read(std::istream& in)
{
    Message::read(in);
    postId = BinaryIO::readInt(in);
    if (postId <= 0)
    {
        throw FileException("A shared post in the file is damaged");
    }
}
