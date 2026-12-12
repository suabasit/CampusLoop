#pragma once
#include "ui/cards/PostCard.h"

class PollPostCard : public PostCard
{
private:
    void vote(int optionIndex);

protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool updateBody(Rectangle area, bool pressed) override;
    bool showsCaption() const override;
    bool opensDetailFromBody() const override;

public:
    PollPostCard(AppContext& context, ScreenManager& navigator, int id);
};