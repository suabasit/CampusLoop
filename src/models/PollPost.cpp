#include "models/PollPost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

PollPost::PollPost()
    : Post()
{
}

PollPost::PollPost(int authorId, const std::string& question, const List<std::string>& optionList)
    : Post(authorId)
{
    setCaption(question);
    if (optionList.count() < 2 || optionList.count() > 4)
    {
        throw ValidationException("A poll needs two to four options");
    }
    for (int i = 0; i < optionList.count(); i++)
    {
        if (TextParser::isBlank(optionList[i]))
        {
            throw ValidationException("A poll option cannot be empty");
        }
        if (optionList[i].length() > 40)
        {
            throw ValidationException("A poll option must be at most 40 characters");
        }
        options.add(optionList[i]);
    }
}

bool PollPost::allowsEmptyCaption() const
{
    return false;
}

int PollPost::optionCount() const
{
    return options.count();
}

const std::string& PollPost::getOption(int index) const
{
    return options[index];
}

void PollPost::vote(int userId, int optionIndex)
{
    if (optionIndex < 0 || optionIndex >= options.count())
    {
        throw ValidationException("That option does not exist");
    }
    if (hasVoted(userId))
    {
        throw ValidationException("You have already voted");
    }
    voterIds.add(userId);
    voterChoices.add(optionIndex);
}

bool PollPost::hasVoted(int userId) const
{
    return voterIds.contains(userId);
}

int PollPost::getChoiceOf(int userId) const
{
    int index = voterIds.indexOf(userId);
    if (index == -1)
    {
        return -1;
    }
    return voterChoices[index];
}

int PollPost::votesFor(int optionIndex) const
{
    int total = 0;
    for (int i = 0; i < voterChoices.count(); i++)
    {
        if (voterChoices[i] == optionIndex)
        {
            total++;
        }
    }
    return total;
}

int PollPost::totalVotes() const
{
    return voterIds.count();
}

void PollPost::removeVotesBy(int userId)
{
    int index = voterIds.indexOf(userId);
    if (index == -1)
    {
        return;
    }
    voterIds.removeAt(index);
    voterChoices.removeAt(index);
}

unsigned char PollPost::getTypeTag() const
{
    return PostTypePoll;
}

std::string PollPost::getTypeName() const
{
    return "Poll";
}

void PollPost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeInt(out, options.count());
    for (int i = 0; i < options.count(); i++)
    {
        BinaryIO::writeString(out, options[i]);
    }
    BinaryIO::writeInt(out, voterIds.count());
    for (int i = 0; i < voterIds.count(); i++)
    {
        BinaryIO::writeInt(out, voterIds[i]);
        BinaryIO::writeInt(out, voterChoices[i]);
    }
}

void PollPost::read(std::istream& in)
{
    Post::read(in);

    int optionTotal = BinaryIO::readInt(in);
    if (optionTotal < 2 || optionTotal > 4)
    {
        throw FileException("The option count of a poll is damaged");
    }
    options.clear();
    for (int i = 0; i < optionTotal; i++)
    {
        options.add(BinaryIO::readString(in));
    }

    int voterTotal = BinaryIO::readInt(in);
    if (voterTotal < 0 || voterTotal > 100000)
    {
        throw FileException("The vote list of a poll is damaged");
    }
    voterIds.clear();
    voterChoices.clear();
    for (int i = 0; i < voterTotal; i++)
    {
        int voter = BinaryIO::readInt(in);
        int choice = BinaryIO::readInt(in);
        if (choice < 0 || choice >= optionTotal)
        {
            throw FileException("A vote in a poll is damaged");
        }
        voterIds.add(voter);
        voterChoices.add(choice);
    }
}

void PollPost::removeTraces(int userId)
{
    Post::removeTraces(userId);
    removeVotesBy(userId);
}