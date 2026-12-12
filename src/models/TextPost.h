#pragma once
#include "models/Post.h"

class TextPost : public Post
{
protected:
    bool allowsEmptyCaption() const override;

public:
    TextPost();
    TextPost(int authorId, const std::string& text);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
};