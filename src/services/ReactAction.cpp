#include "services/ReactAction.h"
#include "core/Exceptions.h"

ReactAction::ReactAction(ChatManager& chatManager, int chat, int message, int user, int before, int after)
    : chats(chatManager), chatId(chat), messageId(message), userId(user), previousCode(before), newCode(after)
{
}

void ReactAction::undo()
{
    Chat* chat = chats.findById(chatId);
    if (chat == nullptr)
    {
        throw ValidationException("That chat no longer exists");
    }
    Message* message = chat->findMessage(messageId);
    if (message == nullptr)
    {
        throw ValidationException("That message no longer exists");
    }
    message->setReaction(userId, previousCode);
    chats.markChanged();
}

void ReactAction::commit()
{
}

std::string ReactAction::describe() const
{
    if (newCode == ReactionNone)
    {
        return "Reaction removed";
    }
    return "Reaction added";
}
