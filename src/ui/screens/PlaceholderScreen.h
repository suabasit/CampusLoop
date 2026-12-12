#pragma once
#include "ui/screens/Screen.h"

class PlaceholderScreen : public Screen
{
private:
    bool withBar;

protected:
    void updateContent() override;
    void drawContent() const override;

public:
    PlaceholderScreen(AppContext& context, const std::string& screenTitle, bool showBar);

    bool usesTopBar() const override;
};