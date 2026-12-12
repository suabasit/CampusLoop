#pragma once
#include "models/Message.h"

class PhotoMessage : public Message
{
private:
    std::string imageName;

public:
    PhotoMessage();
    PhotoMessage(int chatId, int senderId, const std::string& image);

    const std::string& getImageName() const;
    void setImageName(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};