#pragma once
#include "core/UndoableAction.h"
#include "models/Message.h"
#include "services/ChatManager.h"

class UnsendMessageAction : public UndoableAction
{
private:
    ChatManager& chats;
    int chatId;
    Message* message;
    int position;
    bool owned;

    UnsendMessageAction(const UnsendMessageAction& other) = delete;
    UnsendMessageAction& operator=(const UnsendMessageAction& other) = delete;

public:
    UnsendMessageAction(ChatManager& chatManager, int chat, Message* detached, int oldPosition);
    ~UnsendMessageAction();

    void undo() override;
    void commit() override;
    std::string describe() const override;
};
