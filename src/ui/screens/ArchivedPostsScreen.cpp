#include "ui/screens/ArchivedPostsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "services/NewestOrder.h"
#include "core/Theme.h"

namespace
{
    const float headerSpace = 40.0f;
}

ArchivedPostsScreen::ArchivedPostsScreen(AppContext& context)
    : Screen(context, "Archived posts"), knownPosts(-1), knownFlags(-1)
{
}

void ArchivedPostsScreen::onShow()
{
    rebuild();
}

void ArchivedPostsScreen::onResize()
{
    scroll.setBounds(area);
}

void ArchivedPostsScreen::rebuild()
{
    List<Post*> mine;
    app.posts.collectByAuthor(app.currentId(), mine);
    List<Post*> archived;
    for (int i = 0; i < mine.count(); i++)
    {
        if (app.posts.isArchived(mine[i]->getId()))
        {
            archived.add(mine[i]);
        }
    }
    NewestOrder newest;
    newest.apply(archived);
    grid.fill(app, navigator(), archived);
    knownPosts = app.posts.count();
    knownFlags = app.posts.flagStamp();
}

void ArchivedPostsScreen::updateContent()
{
    if (app.posts.count() != knownPosts || app.posts.flagStamp() != knownFlags)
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

void ArchivedPostsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    float top = scroll.getBounds().y - scroll.scrollY();
    scroll.beginClip();
    Painter::text("Only you can see these. Right-click a post to unarchive it.", 12.0f, top + 12.0f, 13.0f, theme.subtext);
    grid.draw(top + headerSpace, area.width);
    scroll.endClip();
    scroll.draw();
    if (grid.count() == 0)
    {
        Painter::textCentered("No archived posts", Rectangle{ 0.0f, area.y + 100.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}
