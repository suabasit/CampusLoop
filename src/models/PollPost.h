#pragma once
#include "models/Post.h"

class PollPost : public Post
{
private:
    List<std::string> options;
    List<int> voterIds;
    List<int> voterChoices;

protected:
    bool allowsEmptyCaption() const override;

public:
    PollPost();
    PollPost(int authorId, const std::string& question, const List<std::string>& optionList);

    int optionCount() const;
    const std::string& getOption(int index) const;

    void vote(int userId, int optionIndex);
    bool hasVoted(int userId) const;
    int getChoiceOf(int userId) const;
    int votesFor(int optionIndex) const;
    int totalVotes() const;
    void removeVotesBy(int userId);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;

    void removeTraces(int userId) override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};