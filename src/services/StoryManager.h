#pragma once
#include <string>
#include "core/List.h"
#include "core/Time.h"
#include "models/Story.h"
#include "models/Highlight.h"

class StoryManager
{
private:
    List<Story*> stories;
    List<Highlight*> highlights;
    bool changed;
    int stamp;

    StoryManager(const StoryManager& other) = delete;
    StoryManager& operator=(const StoryManager& other) = delete;

    void clearAll();

public:
    StoryManager();
    ~StoryManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();
    int changeStamp() const;

    int count() const;
    Story* at(int index) const;
    Story* findById(int id) const;
    void add(Story* story);

    void collectActiveBy(int authorId, const Time& moment, List<Story*>& result) const;
    bool hasActive(int authorId, const Time& moment) const;
    bool hasUnseen(int authorId, int viewerId, const Time& moment) const;
    bool noteSeen(Story& story, int viewerId);

    void removeByAuthor(int authorId, List<std::string>& images);
    void forgetViewer(int userId);

    void collectAllBy(int authorId, List<Story*>& result) const;
    Highlight* findHighlight(int id) const;
    void addHighlight(Highlight* highlight);
    bool removeHighlight(int id);
    void collectHighlightsOf(int ownerId, List<Highlight*>& result) const;
};
