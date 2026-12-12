#include "ui/screens/TagScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "services/SearchEngine.h"
#include "core/Theme.h"

namespace
{
    const float headerSpace = 44.0f;
}

TagScreen::TagScreen(AppContext& context, const std::string& tagName)
    : Screen(context, "#" + tagName), tag(tagName), knownPostCount(-1)
{
}

void TagScreen::onShow()
{
    rebuild();
}

void TagScreen::onResize()
{
    scroll.setBounds(area);
}

void TagScreen::rebuild()
{
    List<Post*> found;
    SearchEngine::findTag(app.posts, tag, found);
    List<Post*> visible;
    for (int i = 0; i < found.count(); i++)
    {
        if (app.rules.canSeePost(app.currentId(), *found[i]) && !app.rules.isGroupPost(*found[i]) && !app.rules.isArchivedPost(*found[i]))
        {
            visible.add(found[i]);
        }
    }
    grid.fill(app, navigator(), visible);
    knownPostCount = app.posts.count();
}

void TagScreen::updateContent()
{
    if (app.posts.count() != knownPostCount)
    {
        rebuild();
    }
    scroll.setContentHeight(headerSpace + grid.height(area.width) + 24.0f);
    scroll.update();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        scroll.beginInput();
        int id = grid.hit(scroll.getBounds().y - scroll.scrollY() + headerSpace, area.width);
        scroll.endInput();
        if (id != 0)
        {
            Links::openPost(app, navigator(), id);
        }
    }
}

void TagScreen::drawContent() const
{
    Theme& theme = Theme::get();
    float top = scroll.getBounds().y - scroll.scrollY();
    scroll.beginClip();
    std::string count = std::to_string(grid.count()) + " posts";
    if (grid.count() == 1)
    {
        count = "1 post";
    }
    Painter::text(count, 16.0f, top + 12.0f, 16.0f, theme.subtext);
    grid.draw(top + headerSpace, area.width);
    scroll.endClip();
    scroll.draw();
    if (grid.count() == 0)
    {
        Painter::textCentered("No posts with this tag", Rectangle{ 0.0f, area.y + 100.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}