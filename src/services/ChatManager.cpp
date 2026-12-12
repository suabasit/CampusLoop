#include "services/ChatManager.h"
#include "services/FileManager.h"
#include "models/TextMessage.h"
#include "models/PhotoMessage.h"
#include "models/SharedPostMessage.h"
#include "models/StoryReplyMessage.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char chatTag = 1;
}

ChatManager::ChatManager()
    : changed(false)
{
}

ChatManager::~ChatManager()
{
    clearAll();
}

void ChatManager::clearAll()
{
    for (int i = 0; i < chats.count(); i++)
    {
        delete chats[i];
    }
    chats.clear();
}

void ChatManager::load()
{
    clearAll();
    changed = false;
    if (!FileManager::exists("messages.dat"))
    {
        return;
    }

    std::string bytes = FileManager::readData("messages.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open messages.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("messages.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag != chatTag)
        {
            throw FileException("messages.dat contains an unknown record");
        }
        Chat* chat = new Chat();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            chat->read(stream);
        }
        catch (...)
        {
            delete chat;
            throw;
        }
        chats.add(chat);
    }
}

void ChatManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("messages.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open messages.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, chats.count());
    for (int i = 0; i < chats.count(); i++)
    {
        BinaryIO::writeRecord(out, chatTag, *chats[i]);
    }
    out.close();
    FileManager::commit("messages.dat");
    changed = false;
}

void ChatManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void ChatManager::markChanged()
{
    changed = true;
}

int ChatManager::count() const
{
    return chats.count();
}

Chat* ChatManager::findById(int id) const
{
    for (int i = 0; i < chats.count(); i++)
    {
        if (chats[i]->getId() == id)
        {
            return chats[i];
        }
    }
    return nullptr;
}

Chat* ChatManager::findBetween(int first, int second) const
{
    for (int i = 0; i < chats.count(); i++)
    {
        if (chats[i]->includes(first) && chats[i]->includes(second))
        {
            return chats[i];
        }
    }
    return nullptr;
}

Chat* ChatManager::openChat(int first, int second)
{
    Chat* existing = findBetween(first, second);
    if (existing != nullptr)
    {
        return existing;
    }
    Chat* chat = new Chat(first, second);
    chats.add(chat);
    changed = true;
    return chat;
}

Message* ChatManager::attach(Chat* chat, Message* message)
{
    try
    {
        chat->addMessage(message);
    }
    catch (...)
    {
        delete message;
        throw;
    }
    changed = true;
    return message;
}

Message* ChatManager::sendText(int chatId, int senderId, const std::string& text)
{
    Chat* chat = findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    Message* message = new TextMessage(chatId, senderId, text);
    return attach(chat, message);
}

Message* ChatManager::sendPhoto(int chatId, int senderId, const std::string& imageName)
{
    Chat* chat = findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    Message* message = new PhotoMessage(chatId, senderId, imageName);
    return attach(chat, message);
}

Message* ChatManager::sendShared(int chatId, int senderId, int postId)
{
    Chat* chat = findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    Message* message = new SharedPostMessage(chatId, senderId, postId);
    return attach(chat, message);
}

Message* ChatManager::sendStoryReply(int chatId, int senderId, int storyId, const std::string& text)
{
    Chat* chat = findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    Message* message = new StoryReplyMessage(chatId, senderId, storyId, text);
    return attach(chat, message);
}

void ChatManager::sortNewestFirst(List<Chat*>& list)
{
    for (int i = 1; i < list.count(); i++)
    {
        Chat* current = list[i];
        int j = i - 1;
        while (j >= 0 && list[j]->getLastActivity() < current->getLastActivity())
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = current;
    }
}

void ChatManager::collectFor(int userId, List<Chat*>& result) const
{
    for (int i = 0; i < chats.count(); i++)
    {
        if (chats[i]->includes(userId))
        {
            result.add(chats[i]);
        }
    }
    sortNewestFirst(result);
}

int ChatManager::unreadTotalFor(int userId) const
{
    int total = 0;
    for (int i = 0; i < chats.count(); i++)
    {
        if (chats[i]->includes(userId))
        {
            total = total + chats[i]->unreadCountFor(userId);
        }
    }
    return total;
}

void ChatManager::markDeliveredTo(int userId)
{
    for (int i = 0; i < chats.count(); i++)
    {
        if (chats[i]->includes(userId))
        {
            if (chats[i]->markDeliveredTo(userId))
            {
                changed = true;
            }
        }
    }
}

void ChatManager::markSeen(int chatId, int userId)
{
    Chat* chat = findById(chatId);
    if (chat == nullptr)
    {
        return;
    }
    if (chat->markSeenBy(userId))
    {
        changed = true;
    }
}

void ChatManager::removeChatsOf(int userId)
{
    for (int i = chats.count() - 1; i >= 0; i--)
    {
        if (chats[i]->includes(userId))
        {
            delete chats[i];
            chats.removeAt(i);
            changed = true;
        }
    }
}

int ChatManager::messageTotal() const
{
    int total = 0;
    for (int i = 0; i < chats.count(); i++)
    {
        total = total + chats[i]->messageCount();
    }
    return total;
}