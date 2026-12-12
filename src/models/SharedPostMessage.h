#pragma once
#include "models/Message.h"

class SharedPostMessage : public Message
{
private:
    int postId;

public:
    SharedPostMessage();
    SharedPostMessage(int chatId, int senderId, int sharedPostId);

    int getPostId() const;

    unsigned char getTypeTag() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
