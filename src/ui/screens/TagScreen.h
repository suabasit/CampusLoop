#pragma once
#include <string>
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/PostGrid.h"

class TagScreen : public Screen
{
private:
    std::string tag;
    ScrollView scroll;
    PostGrid grid;
    int knownPostCount;

    TagScreen(const TagScreen& other) = delete;
    TagScreen& operator=(const TagScreen& other) = delete;

    void rebuild();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    TagScreen(AppContext& context, const std::string& tagName);

    void onShow() override;
};