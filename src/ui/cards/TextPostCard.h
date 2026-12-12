#pragma once
#include "ui/cards/PostCard.h"

class TextPostCard : public PostCard
{
protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool updateBody(Rectangle area, bool pressed) override;
    bool showsCaption() const override;

public:
    TextPostCard(AppContext& context, ScreenManager& navigator, int id);
};