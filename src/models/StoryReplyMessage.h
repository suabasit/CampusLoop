#pragma once
#include "models/Message.h"

class StoryReplyMessage : public Message
{
private:
    int storyId;
    std::string text;

public:
    StoryReplyMessage();
    StoryReplyMessage(int chatId, int senderId, int repliedStoryId, const std::string& replyText);

    int getStoryId() const;
    const std::string& getText() const;

    unsigned char getTypeTag() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
