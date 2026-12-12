#pragma once
#include "models/Post.h"

class NoticePost : public Post
{
private:
    std::string title;

protected:
    int maxCaptionLength() const override;
    bool allowsEmptyCaption() const override;

public:
    NoticePost();
    NoticePost(int authorId, const std::string& noticeTitle, const std::string& body);

    const std::string& getTitle() const;
    void setTitle(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};