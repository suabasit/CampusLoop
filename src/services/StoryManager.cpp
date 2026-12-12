#include "services/StoryManager.h"
#include "services/FileManager.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char storyTag = 1;
    const unsigned char highlightTag = 2;
}

StoryManager::StoryManager()
    : changed(false), stamp(0)
{
}

StoryManager::~StoryManager()
{
    clearAll();
}

void StoryManager::clearAll()
{
    for (int i = 0; i < stories.count(); i++)
    {
        delete stories[i];
    }
    stories.clear();
    for (int i = 0; i < highlights.count(); i++)
    {
        delete highlights[i];
    }
    highlights.clear();
}

void StoryManager::load()
{
    clearAll();
    changed = false;
    stamp++;
    if (!FileManager::exists("stories.dat"))
    {
        return;
    }

    std::string bytes = FileManager::readData("stories.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open stories.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("stories.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag == highlightTag)
        {
            Highlight* highlight = new Highlight();
            try
            {
                std::istringstream stream(block, std::ios::binary);
                highlight->read(stream);
            }
            catch (...)
            {
                delete highlight;
                throw;
            }
            highlights.add(highlight);
            continue;
        }
        if (tag != storyTag)
        {
            continue;
        }
        Story* story = new Story();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            story->read(stream);
        }
        catch (...)
        {
            delete story;
            throw;
        }
        stories.add(story);
    }
}

void StoryManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("stories.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open stories.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, stories.count() + highlights.count());
    for (int i = 0; i < stories.count(); i++)
    {
        BinaryIO::writeRecord(out, storyTag, *stories[i]);
    }
    for (int i = 0; i < highlights.count(); i++)
    {
        BinaryIO::writeRecord(out, highlightTag, *highlights[i]);
    }
    out.close();
    FileManager::commit("stories.dat");
    changed = false;
}

void StoryManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void StoryManager::markChanged()
{
    changed = true;
    stamp++;
}

int StoryManager::changeStamp() const
{
    return stamp;
}

int StoryManager::count() const
{
    return stories.count();
}

Story* StoryManager::at(int index) const
{
    return stories[index];
}

Story* StoryManager::findById(int id) const
{
    for (int i = 0; i < stories.count(); i++)
    {
        if (stories[i]->getId() == id)
        {
            return stories[i];
        }
    }
    return nullptr;
}

void StoryManager::add(Story* story)
{
    if (story == nullptr)
    {
        throw ValidationException("There is no story to add");
    }
    stories.add(story);
    markChanged();
}

void StoryManager::collectActiveBy(int authorId, const Time& moment, List<Story*>& result) const
{
    for (int i = 0; i < stories.count(); i++)
    {
        if (stories[i]->getAuthorId() == authorId && stories[i]->isActiveAt(moment))
        {
            result.add(stories[i]);
        }
    }
}

bool StoryManager::hasActive(int authorId, const Time& moment) const
{
    for (int i = 0; i < stories.count(); i++)
    {
        if (stories[i]->getAuthorId() == authorId && stories[i]->isActiveAt(moment))
        {
            return true;
        }
    }
    return false;
}

bool StoryManager::hasUnseen(int authorId, int viewerId, const Time& moment) const
{
    for (int i = 0; i < stories.count(); i++)
    {
        Story* story = stories[i];
        if (story->getAuthorId() == authorId && story->isActiveAt(moment) && !story->isSeenBy(viewerId))
        {
            return true;
        }
    }
    return false;
}

bool StoryManager::noteSeen(Story& story, int viewerId)
{
    if (!story.markSeenBy(viewerId))
    {
        return false;
    }
    markChanged();
    return true;
}

void StoryManager::removeByAuthor(int authorId, List<std::string>& images)
{
    for (int i = highlights.count() - 1; i >= 0; i--)
    {
        if (highlights[i]->getOwnerId() == authorId)
        {
            delete highlights[i];
            highlights.removeAt(i);
            markChanged();
        }
    }
    for (int i = stories.count() - 1; i >= 0; i--)
    {
        if (stories[i]->getAuthorId() == authorId)
        {
            images.add(stories[i]->getImageName());
            delete stories[i];
            stories.removeAt(i);
            markChanged();
        }
    }
}

void StoryManager::forgetViewer(int userId)
{
    for (int i = 0; i < stories.count(); i++)
    {
        if (stories[i]->removeViewer(userId))
        {
            markChanged();
        }
    }
}

void StoryManager::collectAllBy(int authorId, List<Story*>& result) const
{
    for (int i = stories.count() - 1; i >= 0; i--)
    {
        if (stories[i]->getAuthorId() == authorId)
        {
            result.add(stories[i]);
        }
    }
}

Highlight* StoryManager::findHighlight(int id) const
{
    for (int i = 0; i < highlights.count(); i++)
    {
        if (highlights[i]->getId() == id)
        {
            return highlights[i];
        }
    }
    return nullptr;
}

void StoryManager::addHighlight(Highlight* highlight)
{
    if (highlight == nullptr)
    {
        throw ValidationException("There is no highlight to add");
    }
    highlights.add(highlight);
    markChanged();
}

bool StoryManager::removeHighlight(int id)
{
    for (int i = 0; i < highlights.count(); i++)
    {
        if (highlights[i]->getId() == id)
        {
            delete highlights[i];
            highlights.removeAt(i);
            markChanged();
            return true;
        }
    }
    return false;
}

void StoryManager::collectHighlightsOf(int ownerId, List<Highlight*>& result) const
{
    for (int i = 0; i < highlights.count(); i++)
    {
        if (highlights[i]->getOwnerId() == ownerId)
        {
            result.add(highlights[i]);
        }
    }
}
