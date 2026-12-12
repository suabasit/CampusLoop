#pragma once
#include "ui/widgets/Widget.h"

class ScrollView : public Widget
{
private:
    float offset;
    float contentHeight;

    void clampOffset();

protected:
    MouseCursor cursorKind() const override;

public:
    ScrollView();

    void setContentHeight(float value);
    float getContentHeight() const;
    float scrollY() const;
    void scrollToTop();
    void scrollTo(float value);
    bool isNearBottom(float margin) const;

    void beginClip() const;
    void endClip() const;
    void beginInput() const;
    void endInput() const;

    void update() override;
    void draw() const override;
};