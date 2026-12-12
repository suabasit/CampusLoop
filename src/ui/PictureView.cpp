#include "ui/PictureView.h"

PictureView::PictureView()
    : texture(Texture2D{}), ready(false)
{
}

PictureView::~PictureView()
{
    clear();
}

void PictureView::clear()
{
    if (ready)
    {
        UnloadTexture(texture);
    }
    texture = Texture2D{};
    ready = false;
}

void PictureView::set(const Picture& picture)
{
    clear();
    if (!picture.isLoaded())
    {
        return;
    }
    texture = picture.makeTexture();
    ready = texture.id != 0;
}

bool PictureView::isReady() const
{
    return ready;
}

void PictureView::draw(Rectangle area) const
{
    if (!ready)
    {
        return;
    }
    Rectangle source = Rectangle{ 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    DrawTexturePro(texture, source, area, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
}