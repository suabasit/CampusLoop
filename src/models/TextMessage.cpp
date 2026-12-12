#include "models/TextMessage.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

TextMessage::TextMessage()
    : Message(), text("")
{
}

TextMessage::TextMessage(int chatId, int senderId, const std::string& newText)
    : Message(chatId, senderId), text("")
{
    setText(newText);
}

const std::string& TextMessage::getText() const
{
    return text;
}

void TextMessage::setText(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A message cannot be empty");
    }
    if (value.length() > 500)
    {
        throw ValidationException("A message must be at most 500 characters");
    }
    text = value;
}

unsigned char TextMessage::getTypeTag() const
{
    return MessageTypeText;
}

std::string TextMessage::getPreview() const
{
    return text;
}

void TextMessage::write(std::ostream& out) const
{
    Message::write(out);
    BinaryIO::writeString(out, text);
}

void TextMessage::read(std::istream& in)
{
    Message::read(in);
    setText(BinaryIO::readString(in));
}