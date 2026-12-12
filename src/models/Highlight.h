#pragma once
#include <string>
#include "core/Serializable.h"
#include "core/List.h"

class Highlight : public Serializable
{
private:
    static int nextId;

    int id;
    int ownerId;
    std::string name;
    List<int> storyIds;

    Highlight(const Highlight& other) = delete;
    Highlight& operator=(const Highlight& other) = delete;

public:
    Highlight();
    Highlight(int owner, const std::string& highlightName);

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getOwnerId() const;
    const std::string& getName() const;
    void setName(const std::string& value);

    void setStories(const List<int>& ids);
    bool hasStory(int storyId) const;
    bool removeStory(int storyId);
    int storyCount() const;
    int storyIdAt(int index) const;
    int coverStoryId() const;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
