#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "core/Theme.h"

Avatar::Avatar(ImageStore& imageStore)
    : Widget(), store(imageStore), imageName(""), initialName(""), maskColor(Theme::get().surface)
{
}

void Avatar::setSource(const std::string& image, const std::string& displayName)
{
    imageName = image;
    initialName = displayName;
}

void Avatar::setMaskColor(Color color)
{
    maskColor = color;
}

namespace
{
    // The same name always gets the same colour. All are dark enough for white text.
    Color colorFor(const std::string& name)
    {
        const Color palette[8] =
        {
            Color{ 37, 99, 235, 255 }, Color{ 190, 60, 90, 255 }, Color{ 15, 120, 110, 255 }, Color{ 124, 70, 200, 255 },
            Color{ 180, 83, 20, 255 }, Color{ 60, 120, 50, 255 }, Color{ 165, 50, 150, 255 }, Color{ 70, 85, 110, 255 }
        };
        unsigned int hash = 2166136261u;
        for (char c : name)
        {
            hash = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
        }
        return palette[(hash >> 8) % 8];
    }
}

void Avatar::draw() const
{
    if (!visible)
    {
        return;
    }
    float side = bounds.width;
    if (bounds.height < side)
    {
        side = bounds.height;
    }
    Vector2 center = Vector2{ bounds.x + bounds.width / 2.0f, bounds.y + bounds.height / 2.0f };
    float radius = side / 2.0f;

    Texture2D texture = Texture2D{};
    if (!imageName.empty() && store.getTexture(imageName, texture))
    {
        float edge = static_cast<float>(texture.width);
        if (texture.height < texture.width)
        {
            edge = static_cast<float>(texture.height);
        }
        Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
        Rectangle target = Rectangle{ center.x - radius, center.y - radius, side, side };
        DrawTexturePro(texture, source, target, Vector2{ 0, 0 }, 0.0f, WHITE);
        DrawRing(center, radius, radius * 1.45f, 0.0f, 360.0f, 48, maskColor);
        return;
    }
    Painter::initialCircle(center, radius, initialName, colorFor(initialName));
}
