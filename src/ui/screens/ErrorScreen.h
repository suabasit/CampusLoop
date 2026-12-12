#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/Button.h"

class ErrorScreen : public Screen
{
private:
    std::string message;
    Button closeButton;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    ErrorScreen(AppContext& context, const std::string& text);

    bool usesTopBar() const override;
};