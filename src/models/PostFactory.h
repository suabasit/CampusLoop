#pragma once
#include "models/Post.h"
#include "models/Account.h"

class PostFactory
{
public:
    static Post* createEmpty(unsigned char typeTag);

    static Post* makePhoto(int authorId, const std::string& caption, const std::string& imageName);
    static Post* makeText(int authorId, const std::string& text);
    static Post* makeCarousel(int authorId, const std::string& caption, const List<std::string>& images);
    static Post* makePoll(int authorId, const std::string& question, const List<std::string>& options);
    static Post* makeNotice(const Account& author, const std::string& title, const std::string& body);
    static Post* makeEvent(int authorId, const std::string& title, const std::string& description, const std::string& venue, const Time& when);
    static Post* makeLostFound(int authorId, bool foundItem, const std::string& itemName, const std::string& placeName, const std::string& description);
};