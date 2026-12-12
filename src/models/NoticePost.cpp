#include "models/NoticePost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

NoticePost::NoticePost()
    : Post(), title("")
{
}

NoticePost::NoticePost(int authorId, const std::string& noticeTitle, const std::string& body)
    : Post(authorId), title("")
{
    setTitle(noticeTitle);
    setCaption(body);
}

int NoticePost::maxCaptionLength() const
{
    return 500;
}

bool NoticePost::allowsEmptyCaption() const
{
    return false;
}

const std::string& NoticePost::getTitle() const
{
    return title;
}

void NoticePost::setTitle(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("A notice needs a title");
    }
    if (value.length() > 60)
    {
        throw ValidationException("Notice title must be at most 60 characters");
    }
    title = value;
}

unsigned char NoticePost::getTypeTag() const
{
    return PostTypeNotice;
}

std::string NoticePost::getTypeName() const
{
    return "Notice";
}

std::string NoticePost::getPreview() const
{
    return title;
}

void NoticePost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeString(out, title);
}

void NoticePost::read(std::istream& in)
{
    Post::read(in);
    setTitle(BinaryIO::readString(in));
}