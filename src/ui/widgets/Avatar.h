#pragma once
#include <string>
#include "ui/widgets/Widget.h"
#include "services/ImageStore.h"

class Avatar : public Widget
{
private:
    ImageStore& store;
    std::string imageName;
    std::string initialName;
    Color maskColor;

public:
    explicit Avatar(ImageStore& imageStore);

    void setSource(const std::string& image, const std::string& displayName);
    void setMaskColor(Color color);

    void draw() const override;
};