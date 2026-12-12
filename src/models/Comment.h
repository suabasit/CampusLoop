#pragma once
#include <string>
#include "core/Time.h"
#include "core/List.h"
#include "models/Likeable.h"

class Comment : public Likeable
{
private:
    static int nextId;

    int id;
    int postId;
    int authorId;
    std::string text;
    Time createdAt;
    List<Comment*> replies;

    Comment(const Comment& other) = delete;
    Comment& operator=(const Comment& other) = delete;

public:
    Comment();
    Comment(int newPostId, int newAuthorId, const std::string& newText);
    ~Comment();

    static int peekNextId();
    static void setNextId(int value);

    int getId() const;
    int getPostId() const;
    int getAuthorId() const;
    const std::string& getText() const;
    const Time& getCreatedAt() const;
    void moveBack(long long seconds);
    void setText(const std::string& value);

    Comment* addReply(int replyAuthorId, const std::string& replyText);
    int replyCount() const;
    Comment* getReply(int index) const;
    Comment* findById(int commentId);
    bool removeReply(int commentId);
    int totalCount() const;

    void removeTraces(int userId);

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};
