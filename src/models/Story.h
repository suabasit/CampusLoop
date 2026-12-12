#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/Time.h"
#include "core/List.h"

class Story : public Serializable
{
private:
    static int nextId;

    int id;
    int authorId;
    std::string imageName;
    std::string caption;
    Time createdAt;
    List<int> viewers;

    Story(const Story& other) = delete;
    Story& operator=(const Story& other) = delete;

public:
    static const long long lifeSeconds = 24LL * 60LL * 60LL;

    Story();
    Story(int author, const std::string& image, const std::string& text);

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getAuthorId() const;
    const std::string& getImageName() const;
    const std::string& getCaption() const;
    const Time& getCreatedAt() const;
    void moveBack(long long seconds);
    Time getExpiry() const;

    bool isActiveAt(const Time& moment) const;
    bool isActive() const;
    bool isSeenBy(int userId) const;
    bool markSeenBy(int userId);
    bool removeViewer(int userId);
    int viewerCount() const;
    int viewerAt(int index) const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
