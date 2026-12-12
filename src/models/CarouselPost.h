#pragma once
#include "models/Post.h"

class CarouselPost : public Post
{
private:
    static const int maxImages = 5;
    List<std::string> images;

public:
    CarouselPost();
    CarouselPost(int authorId, const std::string& caption);

    static int getMaxImages();

    void addImage(const std::string& name);
    int imageCount() const;
    const std::string& operator[](int index) const;

    unsigned char getTypeTag() const override;
    std::string getTypeName() const override;

    void collectImages(List<std::string>& result) const override;

    void write(std::ostream& out) const override;
    void read(std::istream& in) override;
};