#include "ui/cards/CarouselPostCard.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "ui/widgets/Widget.h"
#include "models/CarouselPost.h"

namespace
{
    Rectangle leftArrow(Rectangle area)
    {
        return Rectangle{ area.x + 8.0f, area.y + area.height / 2.0f - 20.0f, 40.0f, 40.0f };
    }

    Rectangle rightArrow(Rectangle area)
    {
        return Rectangle{ area.x + area.width - 48.0f, area.y + area.height / 2.0f - 20.0f, 40.0f, 40.0f };
    }

    void drawArrow(Rectangle box, const char* icon)
    {
        Vector2 center = Vector2{ box.x + box.width / 2.0f, box.y + box.height / 2.0f };
        DrawCircleV(center, 17.0f, Fade(BLACK, 0.4f));
        Painter::icon(icon, Rectangle{ center.x - 10.0f, center.y - 10.0f, 20.0f, 20.0f }, WHITE);
    }
}

CarouselPostCard::CarouselPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id), page(0)
{
}

float CarouselPostCard::bodyHeight(float width) const
{
    return width;
}

bool CarouselPostCard::likesOnDoubleClick() const
{
    return true;
}

bool CarouselPostCard::opensDetailFromBody() const
{
    return false;
}

bool CarouselPostCard::updateBody(Rectangle area, bool pressed)
{
    CarouselPost* post = static_cast<CarouselPost*>(findPost());
    if (post == nullptr)
    {
        return false;
    }
    bool overLeft = page > 0 && Viewport::over(leftArrow(area));
    bool overRight = page < post->imageCount() - 1 && Viewport::over(rightArrow(area));
    if (overLeft || overRight)
    {
        Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    if (!pressed)
    {
        return false;
    }
    if (overLeft)
    {
        page--;
        return true;
    }
    if (overRight)
    {
        page++;
        return true;
    }
    return false;
}

void CarouselPostCard::drawBody(Rectangle area) const
{
    CarouselPost* post = static_cast<CarouselPost*>(findPost());
    if (post == nullptr || post->imageCount() == 0)
    {
        return;
    }
    int total = post->imageCount();
    int index = page;
    if (index >= total)
    {
        index = total - 1;
    }
    drawPicture((*post)[index], area);

    if (index > 0)
    {
        drawArrow(leftArrow(area), "back");
    }
    if (index < total - 1)
    {
        drawArrow(rightArrow(area), "forward");
    }

    std::string counter = std::to_string(index + 1) + "/" + std::to_string(total);
    float counterWidth = Painter::width(counter, 13.0f) + 18.0f;
    Rectangle chip = Rectangle{ area.x + area.width - counterWidth - 10.0f, area.y + 10.0f, counterWidth, 24.0f };
    Painter::roundRect(chip, 12.0f, Fade(BLACK, 0.5f));
    Painter::textCentered(counter, chip, 13.0f, WHITE);

    float dotsWidth = (total - 1) * 14.0f;
    float startX = area.x + area.width / 2.0f - dotsWidth / 2.0f;
    for (int i = 0; i < total; i++)
    {
        Color dot = Fade(WHITE, 0.5f);
        if (i == index)
        {
            dot = WHITE;
        }
        DrawCircleV(Vector2{ startX + i * 14.0f, area.y + area.height - 16.0f }, 4.0f, dot);
    }
}

void CarouselPostCard::drawTile(Rectangle area) const
{
    CarouselPost* post = static_cast<CarouselPost*>(findPost());
    if (post == nullptr || post->imageCount() == 0)
    {
        return;
    }
    drawPicture((*post)[0], area);
    Rectangle chip = Rectangle{ area.x + area.width - 32.0f, area.y + 6.0f, 26.0f, 20.0f };
    Painter::roundRect(chip, 10.0f, Fade(BLACK, 0.5f));
    Painter::textCentered(std::to_string(post->imageCount()), chip, 12.0f, WHITE);
}