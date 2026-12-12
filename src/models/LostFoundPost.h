#pragma once
#include "models/Post.h"

enum LostFoundStatus
{
    LostFoundOpen = 0,
    LostFoundClaimed = 1
};

class LostFoundPost : public Post
{
private:
    bool found;
    std::string item;
    std::string place;
    LostFoundStatus status;

public:
    LostFoundPost();
    LostFoundPost(int authorId, bool foundItem, const std::string& itemName, const std::string& placeName, const std::string& description);

    bool isFoundItem() const;
    const std::string& getItem() const;
    const std::string& getPlace() const;
    LostFoundStatus getStatus() const;
    std::string getStatusName() const;
    bool isOpen() const;

    void setItem(const std::string& value);
    void setPlace(const std::string& value);
    void claim(int userId);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getPreview() const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};