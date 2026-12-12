#pragma once
#include "ui/bubbles/MessageBubble.h"
#include "models/Post.h"

class SharedPostBubble : public MessageBubble
{
private:
    Post* sharedPost() const;
    bool hasPicture(std::string& name) const;

protected:
    float bodyHeight(float maxWidth) const override;
    float bodyWidth(float maxWidth) const override;
    void drawBody(Rectangle box, bool mine) const override;

public:
    SharedPostBubble(AppContext& context, int chat, int message);

    bool onPress(ScreenManager& nav) override;
};
