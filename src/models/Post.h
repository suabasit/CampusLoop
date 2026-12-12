#pragma once
#include <string>
#include "core/Time.h"
#include "core/List.h"
#include "models/Likeable.h"

enum PostType
{
    PostTypePhoto = 1,
    PostTypeText = 2,
    PostTypeCarousel = 3,
    PostTypePoll = 4,
    PostTypeNotice = 5,
    PostTypeLostFound = 6,
    PostTypeEvent = 7
};

class Post : public Likeable
{
private:
    static int nextId;

    int id;
    int authorId;
    std::string caption;
    Time createdAt;
    bool draft;
    long long releaseAt;
    bool capsule;

protected:
    Post();
    explicit Post(int newAuthorId);

    virtual int maxCaptionLength() const;
    virtual bool allowsEmptyCaption() const;

public:
    virtual ~Post();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getAuthorId() const;
    const std::string& getCaption() const;
    const Time& getCreatedAt() const;
    void moveBack(long long seconds);

    void setCaption(const std::string& value);
    void getTags(List<std::string>& result) const;
    bool hasTag(const std::string& tag) const;

    virtual unsigned char getTypeTag() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual std::string getPreview() const;

    bool isDraft() const;
    void setDraft(bool value);
    void markPublishedNow();
    bool hasRelease() const;
    Time getReleaseTime() const;
    bool isCapsule() const;
    void scheduleRelease(const Time& when, bool asCapsule);
    void restoreRelease(long long seconds, bool asCapsule);
    void clearRelease();
    bool isLiveAt(const Time& now) const;
    Time getShownAt() const;

    virtual void collectImages(List<std::string>& result) const;
    virtual void removeTraces(int userId);

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};

bool operator<(const Post& a, const Post& b);
bool operator>(const Post& a, const Post& b);
