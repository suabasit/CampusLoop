#pragma once
#include "ui/cards/PostCard.h"

class LostFoundPostCard : public PostCard
{
private:
    bool viewerIsPoster() const;

protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool updateBody(Rectangle area, bool pressed) override;

public:
    LostFoundPostCard(AppContext& context, ScreenManager& navigator, int id);
};