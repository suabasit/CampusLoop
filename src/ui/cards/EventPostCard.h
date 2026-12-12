#pragma once
#include "ui/cards/PostCard.h"

class EventPostCard : public PostCard
{
private:
    float headHeight(float width) const;
    Rectangle answerRect(Rectangle area, int answer) const;
    void answer(int choice);

protected:
    float bodyHeight(float width) const override;
    void drawBody(Rectangle area) const override;
    bool updateBody(Rectangle area, bool pressed) override;
    bool opensDetailFromBody() const override;

public:
    EventPostCard(AppContext& context, ScreenManager& navigator, int id);
};
