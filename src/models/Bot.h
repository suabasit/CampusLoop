#pragma once
#include "models/Account.h"

class Bot : public Account
{
private:
    int replyDelaySeconds;
    int replyCounter;

public:
    Bot();
    Bot(const std::string& username, const std::string& displayName);

    int getReplyDelay() const;
    void setReplyDelay(int seconds);
    std::string nextReply();

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getBadge() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};