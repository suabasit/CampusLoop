#include "models/Bot.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

namespace
{
    const int replyTotal = 5;

    const char* replies[replyTotal] =
    {
        "Hey! Nice to hear from you.",
        "That sounds great, tell me more.",
        "Haha, I was just about to say that.",
        "Good one! Keep posting.",
        "I am only a practice bot, but I like it."
    };
}

Bot::Bot()
    : Account(), replyDelaySeconds(2), replyCounter(0)
{
}

Bot::Bot(const std::string& username, const std::string& displayName)
    : Account(username, displayName, "bot-practice"), replyDelaySeconds(2), replyCounter(0)
{
}

int Bot::getReplyDelay() const
{
    return replyDelaySeconds;
}

void Bot::setReplyDelay(int seconds)
{
    if (seconds < 0 || seconds > 60)
    {
        throw ValidationException("Reply delay must be between 0 and 60 seconds");
    }
    replyDelaySeconds = seconds;
}

std::string Bot::nextReply()
{
    std::string reply = replies[replyCounter % replyTotal];
    replyCounter++;
    return reply;
}

unsigned char Bot::getTypeTag() const
{
    return TypeBot;
}

std::string Bot::getTypeName() const
{
    return "Bot";
}

std::string Bot::getBadge() const
{
    return "Bot";
}

void Bot::write(std::ostream& out) const
{
    Account::write(out);
    BinaryIO::writeInt(out, replyDelaySeconds);
}

void Bot::read(std::istream& in)
{
    Account::read(in);
    setReplyDelay(BinaryIO::readInt(in));
}