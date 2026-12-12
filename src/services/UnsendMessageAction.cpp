#include "services/UnsendMessageAction.h"
#include "core/Exceptions.h"

UnsendMessageAction::UnsendMessageAction(ChatManager& chatManager, int chat, Message* detached, int oldPosition)
    : chats(chatManager), chatId(chat), message(detached), position(oldPosition), owned(true)
{
    if (detached == nullptr)
    {
        throw ValidationException("There is no message to unsend");
    }
}

UnsendMessageAction::~UnsendMessageAction()
{
    if (owned)
    {
        delete message;
    }
}

void UnsendMessageAction::undo()
{
    if (!owned)
    {
        throw ValidationException("There is nothing to restore");
    }
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    chat->insertMessage(message, position);
    chats.markChanged();
    message = nullptr;
    owned = false;
}

void UnsendMessageAction::commit()
{
    if (!owned)
    {
        return;
    }
    delete message;
    message = nullptr;
    owned = false;
}

std::string UnsendMessageAction::describe() const
{
    return "Message unsent";
}
