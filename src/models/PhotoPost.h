#pragma once
#include "models/Post.h"

class PhotoPost : public Post
{
private:
    std::string imageName;

public:
    PhotoPost();
    PhotoPost(int authorId, const std::string& caption, const std::string& image);

    const std::string& getImageName() const;
    void setImageName(const std::string& value);

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;
    std::string getPreview() const override;

    void collectImages(List<std::string>& result) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};