#pragma once
#include "core/List.h"
#include "core/EventBus.h"
#include "services/ChatManager.h"
#include "services/UserManager.h"

class BotService
{
private:
    ChatManager& chats;
    UserManager& users;
    EventBus& bus;
    List<int> chatIds;
    List<int> botIds;
    List<long long> dueTimes;

    BotService(const BotService& other) = delete;
    BotService& operator=(const BotService& other) = delete;

public:
    BotService(ChatManager& chatManager, UserManager& userManager, EventBus& eventBus);

    void onUserMessage(int chatId, int senderId);
    void tick();
};