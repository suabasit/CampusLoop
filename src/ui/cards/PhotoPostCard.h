#pragma once
#include "ui/cards/PostCard.h"

class PhotoPostCard : public PostCard
{
protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool likesOnDoubleClick() const override;
    bool opensDetailFromBody() const override;

public:
    PhotoPostCard(AppContext& context, ScreenManager& navigator, int id);
    void drawTile(Rectangle area) const override;
};