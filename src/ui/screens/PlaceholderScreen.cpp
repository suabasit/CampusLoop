#include "ui/screens/PlaceholderScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"

PlaceholderScreen::PlaceholderScreen(AppContext& context, const std::string& screenTitle, bool showBar)
    : Screen(context, screenTitle), withBar(showBar)
{
}

bool PlaceholderScreen::usesTopBar() const
{
    return withBar;
}

void PlaceholderScreen::updateContent()
{
}

void PlaceholderScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle upper = Rectangle{ area.x, area.y + area.height / 2.0f - 30.0f, area.width, 30.0f };
    Rectangle lower = Rectangle{ area.x, area.y + area.height / 2.0f + 6.0f, area.width, 24.0f };
    Painter::textCentered(title, upper, 26.0f, theme.text);
    Painter::textCentered("Coming in a later batch", lower, 16.0f, theme.subtext);
}