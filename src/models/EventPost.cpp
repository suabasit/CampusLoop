#include "models/EventPost.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"

EventPost::EventPost()
    : Post(), title(""), venue(""), startsAt(Time::now())
{
}

EventPost::EventPost(int authorId, const std::string& eventTitle, const std::string& description, const std::string& place, const Time& when)
    : Post(authorId), title(""), venue(""), startsAt(when)
{
    setTitle(eventTitle);
    setVenue(place);
    setCaption(description);
    if (when <= Time::now())
    {
        throw ValidationException("The event must be in the future");
    }
}

bool EventPost::isValidAnswer(int answer)
{
    return answer >= RsvpGoing && answer <= RsvpNotGoing;
}

int EventPost::answerCount()
{
    return 3;
}

std::string EventPost::answerName(int answer)
{
    if (answer == RsvpGoing)
    {
        return "Going";
    }
    if (answer == RsvpMaybe)
    {
        return "Maybe";
    }
    return "Can't go";
}

const std::string& EventPost::getTitle() const
{
    return title;
}

const std::string& EventPost::getVenue() const
{
    return venue;
}

const Time& EventPost::getStartsAt() const
{
    return startsAt;
}

bool EventPost::hasEnded() const
{
    return startsAt <= Time::now();
}

void EventPost::setTitle(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("An event needs a title");
    }
    if (value.length() > 60)
    {
        throw ValidationException("Event title must be at most 60 characters");
    }
    title = value;
}

void EventPost::setVenue(const std::string& value)
{
    if (TextParser::isBlank(value))
    {
        throw ValidationException("An event needs a venue");
    }
    if (value.length() > 60)
    {
        throw ValidationException("Venue must be at most 60 characters");
    }
    venue = value;
}

void EventPost::respond(int userId, int answer)
{
    if (userId <= 0)
    {
        throw ValidationException("That account does not exist");
    }
    if (!isValidAnswer(answer))
    {
        throw ValidationException("That answer does not exist");
    }
    if (hasEnded())
    {
        throw ValidationException("This event has already started");
    }
    int index = responders.indexOf(userId);
    if (index == -1)
    {
        responders.add(userId);
        answers.add(answer);
        return;
    }
    answers[index] = answer;
}

int EventPost::answerOf(int userId) const
{
    int index = responders.indexOf(userId);
    if (index == -1)
    {
        return -1;
    }
    return answers[index];
}

int EventPost::countFor(int answer) const
{
    int total = 0;
    for (int i = 0; i < answers.count(); i++)
    {
        if (answers[i] == answer)
        {
            total++;
        }
    }
    return total;
}

int EventPost::responseTotal() const
{
    return responders.count();
}

unsigned char EventPost::getTypeTag() const
{
    return PostTypeEvent;
}

std::string EventPost::getTypeName() const
{
    return "Event";
}

std::string EventPost::getPreview() const
{
    return title;
}

void EventPost::removeTraces(int userId)
{
    Post::removeTraces(userId);
    int index = responders.indexOf(userId);
    if (index != -1)
    {
        responders.removeAt(index);
        answers.removeAt(index);
    }
}

void EventPost::write(std::ostream& out) const
{
    Post::write(out);
    BinaryIO::writeString(out, title);
    BinaryIO::writeString(out, venue);
    BinaryIO::writeLong(out, startsAt.getSeconds());
    BinaryIO::writeInt(out, responders.count());
    for (int i = 0; i < responders.count(); i++)
    {
        BinaryIO::writeInt(out, responders[i]);
        BinaryIO::writeInt(out, answers[i]);
    }
}

void EventPost::read(std::istream& in)
{
    Post::read(in);
    setTitle(BinaryIO::readString(in));
    setVenue(BinaryIO::readString(in));
    startsAt = Time(BinaryIO::readLong(in));

    int total = BinaryIO::readInt(in);
    if (total < 0 || total > 100000)
    {
        throw FileException("The answer list of an event is damaged");
    }
    responders.clear();
    answers.clear();
    for (int i = 0; i < total; i++)
    {
        int user = BinaryIO::readInt(in);
        int answer = BinaryIO::readInt(in);
        if (!isValidAnswer(answer) || responders.contains(user))
        {
            throw FileException("An answer of an event is damaged");
        }
        responders.add(user);
        answers.add(answer);
    }
}
