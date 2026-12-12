#include "services/BotService.h"
#include "models/Bot.h"
#include "core/Time.h"

BotService::BotService(ChatManager& chatManager, UserManager& userManager, EventBus& eventBus)
    : chats(chatManager), users(userManager), bus(eventBus)
{
}

void BotService::onUserMessage(int chatId, int senderId)
{
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        return;
    }
    Account* sender = users.findById(senderId);
    Account* other = users.findById(chat->otherUser(senderId));
    if (sender == nullptr || other == nullptr)
    {
        return;
    }
    if (dynamic_cast<Bot*>(sender) != nullptr)
    {
        return;
    }
    Bot* bot = dynamic_cast<Bot*>(other);
    if (bot == nullptr)
    {
        return;
    }
    chats.markDeliveredTo(bot->getId());
    chatIds.add(chatId);
    botIds.add(bot->getId());
    dueTimes.add(Time::now().getSeconds() + bot->getReplyDelay());
}

void BotService::tick()
{
    int i = 0;
    while (i < dueTimes.count())
    {
        if (Time::now().getSeconds() < dueTimes[i])
        {
            i++;
            continue;
        }

        int chatId = chatIds[i];
        int botId = botIds[i];
        chatIds.removeAt(i);
        botIds.removeAt(i);
        dueTimes.removeAt(i);

        Account* account = users.findById(botId);
        Chat* chat = chats.findById(chatId);
        if (account == nullptr || chat == nullptr)
        {
            continue;
        }
        Bot* bot = dynamic_cast<Bot*>(account);
        if (bot == nullptr)
        {
            continue;
        }

        chats.markSeen(chatId, botId);
        chats.sendText(chatId, botId, bot->nextReply());
        bus.publish(Event(EventMessage, botId, chat->otherUser(botId), chatId, ""));
    }
}