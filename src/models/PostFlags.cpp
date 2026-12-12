#include "models/PostFlags.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"

bool PostFlags::isArchived(int postId) const
{
    return archived.contains(postId);
}

bool PostFlags::isPinned(int postId) const
{
    return pinned.contains(postId);
}

void PostFlags::setArchived(int postId, bool value)
{
    if (value)
    {
        if (!archived.contains(postId))
        {
            archived.add(postId);
        }
        pinned.removeItem(postId);
        return;
    }
    archived.removeItem(postId);
}

void PostFlags::setPinned(int postId, bool value)
{
    if (value)
    {
        if (!pinned.contains(postId))
        {
            pinned.add(postId);
        }
        return;
    }
    pinned.removeItem(postId);
}

void PostFlags::forget(int postId)
{
    archived.removeItem(postId);
    pinned.removeItem(postId);
}

void PostFlags::clear()
{
    archived.clear();
    pinned.clear();
    clearStates();
}

void PostFlags::clearStates()
{
    drafts.clear();
    releaseIds.clear();
    releaseTimes.clear();
    capsuleMarks.clear();
}

void PostFlags::addDraft(int postId)
{
    drafts.add(postId);
}

void PostFlags::addRelease(int postId, long long seconds, bool asCapsule)
{
    releaseIds.add(postId);
    releaseTimes.add(seconds);
    if (asCapsule)
    {
        capsuleMarks.add(1);
    }
    else
    {
        capsuleMarks.add(0);
    }
}

int PostFlags::draftCount() const
{
    return drafts.count();
}

int PostFlags::draftAt(int index) const
{
    return drafts[index];
}

int PostFlags::releaseCount() const
{
    return releaseIds.count();
}

int PostFlags::releaseIdAt(int index) const
{
    return releaseIds[index];
}

long long PostFlags::releaseTimeAt(int index) const
{
    return releaseTimes[index];
}

bool PostFlags::releaseIsCapsule(int index) const
{
    return capsuleMarks[index] == 1;
}

void PostFlags::write(std::ostream& out) const
{
    BinaryIO::writeInt(out, archived.count());
    for (int i = 0; i < archived.count(); i++)
    {
        BinaryIO::writeInt(out, archived[i]);
    }
    BinaryIO::writeInt(out, pinned.count());
    for (int i = 0; i < pinned.count(); i++)
    {
        BinaryIO::writeInt(out, pinned[i]);
    }
    BinaryIO::writeInt(out, drafts.count());
    for (int i = 0; i < drafts.count(); i++)
    {
        BinaryIO::writeInt(out, drafts[i]);
    }
    BinaryIO::writeInt(out, releaseIds.count());
    for (int i = 0; i < releaseIds.count(); i++)
    {
        BinaryIO::writeInt(out, releaseIds[i]);
        BinaryIO::writeLong(out, releaseTimes[i]);
        BinaryIO::writeInt(out, capsuleMarks[i]);
    }
}

void PostFlags::read(std::istream& in)
{
    clear();
    int archivedTotal = BinaryIO::readInt(in);
    if (archivedTotal < 0 || archivedTotal > 100000)
    {
        throw FileException("The archive list in posts.dat is damaged");
    }
    for (int i = 0; i < archivedTotal; i++)
    {
        archived.add(BinaryIO::readInt(in));
    }
    int pinnedTotal = BinaryIO::readInt(in);
    if (pinnedTotal < 0 || pinnedTotal > 100000)
    {
        throw FileException("The pin list in posts.dat is damaged");
    }
    for (int i = 0; i < pinnedTotal; i++)
    {
        pinned.add(BinaryIO::readInt(in));
    }
    if (in.peek() == std::char_traits<char>::eof())
    {
        return;
    }
    int draftTotal = BinaryIO::readInt(in);
    if (draftTotal < 0 || draftTotal > 100000)
    {
        throw FileException("The draft list in posts.dat is damaged");
    }
    for (int i = 0; i < draftTotal; i++)
    {
        drafts.add(BinaryIO::readInt(in));
    }
    int releaseTotal = BinaryIO::readInt(in);
    if (releaseTotal < 0 || releaseTotal > 100000)
    {
        throw FileException("The release list in posts.dat is damaged");
    }
    for (int i = 0; i < releaseTotal; i++)
    {
        int postId = BinaryIO::readInt(in);
        long long seconds = BinaryIO::readLong(in);
        int mark = BinaryIO::readInt(in);
        if (mark != 0 && mark != 1)
        {
            throw FileException("A release in posts.dat is damaged");
        }
        addRelease(postId, seconds, mark == 1);
    }
}
