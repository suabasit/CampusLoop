#pragma once
#include "models/Post.h"

enum RsvpAnswer
{
    RsvpGoing = 0,
    RsvpMaybe = 1,
    RsvpNotGoing = 2
};

class EventPost : public Post
{
private:
    std::string title;
    std::string venue;
    Time startsAt;
    List<int> responders;
    List<int> answers;

    static bool isValidAnswer(int answer);

public:
    EventPost();
    EventPost(int authorId, const std::string& eventTitle, const std::string& description, const std::string& place, const Time& when);

    static int answerCount();
    static std::string answerName(int answer);

    const std::string& getTitle() const;
    const std::string& getVenue() const;
    const Time& getStartsAt() const;
    bool hasEnded() const;

    void setTitle(const std::string& value);
    void setVenue(const std::string& value);

    void respond(int userId, int answer);
    int answerOf(int userId) const;
    int countFor(int answer) const;
    int responseTotal() const;

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getPreview() const override;
    void removeTraces(int userId) override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
