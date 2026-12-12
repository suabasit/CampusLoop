#include "models/PostFactory.h"
#include "models/PhotoPost.h"
#include "models/TextPost.h"
#include "models/CarouselPost.h"
#include "models/PollPost.h"
#include "models/NoticePost.h"
#include "models/LostFoundPost.h"
#include "models/EventPost.h"
#include "core/Exceptions.h"

Post* PostFactory::createEmpty(unsigned char typeTag)
{
    if (typeTag == PostTypePhoto)
    {
        return new PhotoPost();
    }
    if (typeTag == PostTypeText)
    {
        return new TextPost();
    }
    if (typeTag == PostTypeCarousel)
    {
        return new CarouselPost();
    }
    if (typeTag == PostTypePoll)
    {
        return new PollPost();
    }
    if (typeTag == PostTypeNotice)
    {
        return new NoticePost();
    }
    if (typeTag == PostTypeLostFound)
    {
        return new LostFoundPost();
    }
    if (typeTag == PostTypeEvent)
    {
        return new EventPost();
    }
    throw FileException("Unknown post type in file");
}

Post* PostFactory::makePhoto(int authorId, const std::string& caption, const std::string& imageName)
{
    return new PhotoPost(authorId, caption, imageName);
}

Post* PostFactory::makeText(int authorId, const std::string& text)
{
    return new TextPost(authorId, text);
}

Post* PostFactory::makeCarousel(int authorId, const std::string& caption, const List<std::string>& images)
{
    if (images.count() < 1)
    {
        throw ValidationException("A carousel needs at least one picture");
    }
    if (images.count() > CarouselPost::getMaxImages())
    {
        throw ValidationException("A carousel can hold at most 5 pictures");
    }
    CarouselPost* post = new CarouselPost(authorId, caption);
    try
    {
        for (int i = 0; i < images.count(); i++)
        {
            post->addImage(images[i]);
        }
    }
    catch (...)
    {
        delete post;
        throw;
    }
    return post;
}

Post* PostFactory::makePoll(int authorId, const std::string& question, const List<std::string>& options)
{
    return new PollPost(authorId, question, options);
}

Post* PostFactory::makeNotice(const Account& author, const std::string& title, const std::string& body)
{
    if (!author.canPostNotice())
    {
        throw PermissionException("Only Faculty, Society and Admin accounts can post notices");
    }
    return new NoticePost(author.getId(), title, body);
}

Post* PostFactory::makeLostFound(int authorId, bool foundItem, const std::string& itemName, const std::string& placeName, const std::string& description)
{
    return new LostFoundPost(authorId, foundItem, itemName, placeName, description);
}
Post* PostFactory::makeEvent(int authorId, const std::string& title, const std::string& description, const std::string& venue, const Time& when)
{
    return new EventPost(authorId, title, description, venue, when);
}
