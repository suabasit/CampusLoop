#pragma once
#include "core/UndoableAction.h"
#include "services/ChatManager.h"

class ReactAction : public UndoableAction
{
private:
    ChatManager& chats;
    int chatId;
    int messageId;
    int userId;
    int previousCode;
    int newCode;

    ReactAction(const ReactAction& other) = delete;
    ReactAction& operator=(const ReactAction& other) = delete;

public:
    ReactAction(ChatManager& chatManager, int chat, int message, int user, int before, int after);

    void undo() override;
    void commit() override;
    std::string describe() const override;
};
