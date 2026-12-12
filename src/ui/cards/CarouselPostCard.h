#pragma once
#include "ui/cards/PostCard.h"

class CarouselPostCard : public PostCard
{
private:
    int page;

protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool updateBody(Rectangle area, bool pressed) override;
    bool likesOnDoubleClick() const override;
    bool opensDetailFromBody() const override;

public:
    CarouselPostCard(AppContext& context, ScreenManager& navigator, int id);
    void drawTile(Rectangle area) const override;
};