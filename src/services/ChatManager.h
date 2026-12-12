#pragma once
#include <string>
#include "core/List.h"
#include "models/Chat.h"

class ChatManager
{
private:
    List<Chat*> chats;
    bool changed;

    ChatManager(const ChatManager& other) = delete;
    ChatManager& operator=(const ChatManager& other) = delete;

    void clearAll();
    Message* attach(Chat* chat, Message* message);
    static void sortNewestFirst(List<Chat*>& list);

public:
    ChatManager();
    ~ChatManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();

    int count() const;
    int messageTotal() const;
    Chat* findById(int id) const;
    Chat* findBetween(int first, int second) const;
    Chat* openChat(int first, int second);

    Message* sendText(int chatId, int senderId, const std::string& text);
    Message* sendPhoto(int chatId, int senderId, const std::string& imageName);
    Message* sendShared(int chatId, int senderId, int postId);
    Message* sendStoryReply(int chatId, int senderId, int storyId, const std::string& text);

    void collectFor(int userId, List<Chat*>& result) const;
    int unreadTotalFor(int userId) const;
    void markDeliveredTo(int userId);
    void markSeen(int chatId, int userId);
    void removeChatsOf(int userId);
};