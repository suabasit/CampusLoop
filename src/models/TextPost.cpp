#include "models/TextPost.h"

TextPost::TextPost()
    : Post()
{
}

TextPost::TextPost(int authorId, const std::string& text)
    : Post(authorId)
{
    setCaption(text);
}

bool TextPost::allowsEmptyCaption() const
{
    return false;
}

unsigned char TextPost::getTypeTag() const
{
    return PostTypeText;
}

std::string TextPost::getTypeName() const
{
    return "Text";
}