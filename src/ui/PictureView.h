#pragma once
#include "raylib.h"
#include "services/Picture.h"

class PictureView
{
private:
    Texture2D texture;
    bool ready;

    PictureView(const PictureView& other) = delete;
    PictureView& operator=(const PictureView& other) = delete;

public:
    PictureView();
    ~PictureView();

    void set(const Picture& picture);
    void clear();
    bool isReady() const;
    void draw(Rectangle area) const;
};