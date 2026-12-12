#pragma once
#include "ui/bubbles/MessageBubble.h"

class PhotoBubble : public MessageBubble
{
protected:
    float bodyHeight(float maxWidth) const override;
    float bodyWidth(float maxWidth) const override;
    void drawBody(Rectangle box, bool mine) const override;

public:
    PhotoBubble(AppContext& context, int chat, int message);
};