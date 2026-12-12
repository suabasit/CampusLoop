#include "ui/screens/Screen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

Screen::Screen(AppContext& context, const std::string& screenTitle)
    : nav(nullptr), externalArea(false), app(context), area(Rectangle{ 0, 0, 0, 0 }), title(screenTitle)
{
    backButton.setIcon("back");
    backButton.setStyle(ButtonPlain);
    backButton.setTooltip("Back");
}

Screen::~Screen()
{
}

void Screen::attach(ScreenManager* manager)
{
    nav = manager;
}

ScreenManager& Screen::navigator() const
{
    return *nav;
}

void Screen::setArea(Rectangle newArea)
{
    area = newArea;
    externalArea = true;
}

void Screen::refreshArea()
{
    if (externalArea)
    {
        return;
    }
    float top = 0.0f;
    if (usesTopBar())
    {
        top = topBarHeight;
    }
    area = Rectangle{ 0.0f, top, static_cast<float>(Viewport::width()), static_cast<float>(Viewport::height()) - top };
}

void Screen::resize()
{
    refreshArea();
    backButton.setBounds(Rectangle{ 4.0f, 4.0f, 44.0f, 44.0f });
    onResize();
}

void Screen::onResize()
{
}

void Screen::onShow()
{
}

bool Screen::usesTopBar() const
{
    return true;
}

const std::string& Screen::getTitle() const
{
    return title;
}

void Screen::update()
{
    if (usesTopBar())
    {
        backButton.update();
        if (backButton.wasClicked())
        {
            navigator().pop();
        }
    }
    updateContent();
}

void Screen::drawTopBar() const
{
    Theme& theme = Theme::get();
    Rectangle bar = Rectangle{ 0.0f, 0.0f, static_cast<float>(Viewport::width()), topBarHeight };
    DrawRectangleRec(bar, theme.surface);
    DrawRectangle(0, static_cast<int>(topBarHeight) - 1, Viewport::width(), 1, theme.border);
    backButton.draw();
    std::string shown = Painter::fitted(title, 20.0f, Viewport::width() - 120.0f);
    Painter::text(shown, 56.0f, (topBarHeight - 20.0f) / 2.0f, 20.0f, theme.text);
}

void Screen::draw() const
{
    DrawRectangleRec(area, Theme::get().background);
    drawContent();
    if (usesTopBar())
    {
        drawTopBar();
    }
}