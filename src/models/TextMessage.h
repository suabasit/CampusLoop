#pragma once
#include "models/Message.h"

class TextMessage : public Message
{
private:
    std::string text;

public:
    TextMessage();
    TextMessage(int chatId, int senderId, const std::string& newText);

    const std::string& getText() const;
    void setText(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};