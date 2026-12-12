#include "ui/screens/ErrorScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"

ErrorScreen::ErrorScreen(AppContext& context, const std::string& text)
    : Screen(context, "Cannot start"), message(text), closeButton("Close", ButtonFilled)
{
}

bool ErrorScreen::usesTopBar() const
{
    return false;
}

void ErrorScreen::onResize()
{
    closeButton.setBounds(Rectangle{ 32.0f, area.height - 90.0f, area.width - 64.0f, 48.0f });
}

void ErrorScreen::updateContent()
{
    closeButton.update();
    if (closeButton.wasClicked())
    {
        app.requestQuit();
    }
}

void ErrorScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Painter::text("CampusLoop could not start", 32.0f, 110.0f, 24.0f, theme.danger);
    float used = Painter::drawWrapped(message, 32.0f, 160.0f, area.width - 64.0f, 18.0f, theme.text, 6.0f);
    Painter::drawWrapped("Fix or move the damaged file in the data folder, then start the program again. Nothing was overwritten.", 32.0f, 160.0f + used + 20.0f, area.width - 64.0f, 16.0f, theme.subtext, 5.0f);
    closeButton.draw();
}