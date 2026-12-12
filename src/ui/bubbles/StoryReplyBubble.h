#pragma once
#include "ui/bubbles/MessageBubble.h"
#include "models/Story.h"

class StoryReplyBubble : public MessageBubble
{
private:
    Story* repliedStory() const;
    std::string replyText() const;

protected:
    float bodyHeight(float maxWidth) const override;
    float bodyWidth(float maxWidth) const override;
    void drawBody(Rectangle box, bool mine) const override;

public:
    StoryReplyBubble(AppContext& context, int chat, int message);

    bool onPress(ScreenManager& nav) override;
};
