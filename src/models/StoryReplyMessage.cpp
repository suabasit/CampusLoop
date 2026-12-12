#include "models/StoryReplyMessage.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

StoryReplyMessage::StoryReplyMessage()
    : Message(), storyId(0), text("")
{
}

StoryReplyMessage::StoryReplyMessage(int chatId, int senderId, int repliedStoryId, const std::string& replyText)
    : Message(chatId, senderId), storyId(repliedStoryId), text("")
{
    if (repliedStoryId <= 0)
    {
        throw ValidationException("There is no story to reply to");
    }
    if (TextParser::isBlank(replyText))
    {
        throw ValidationException("Write a reply first");
    }
    if (replyText.length() > 500)
    {
        throw ValidationException("A message must be at most 500 characters");
    }
    text = replyText;
}

int StoryReplyMessage::getStoryId() const
{
    return storyId;
}

const std::string& StoryReplyMessage::getText() const
{
    return text;
}

unsigned char StoryReplyMessage::getTypeTag() const
{
    return MessageTypeStoryReply;
}

std::string StoryReplyMessage::getPreview() const
{
    return "Story reply: " + text;
}

void StoryReplyMessage::write(std::ostream& out) const
{
    Message::write(out);
    BinaryIO::writeInt(out, storyId);
    BinaryIO::writeString(out, text);
}

void StoryReplyMessage::read(std::istream& in)
{
    Message::read(in);
    storyId = BinaryIO::readInt(in);
    text = BinaryIO::readString(in);
    if (storyId <= 0 || text.empty())
    {
        throw FileException("A story reply in the file is damaged");
    }
}
