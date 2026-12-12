#include "ui/screens/PostQueueScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "core/TextParser.h"
#include "ui/Viewport.h"
#include "services/NewestOrder.h"
#include "core/Theme.h"
#include "core/Time.h"
#include "models/Post.h"

namespace
{
    const float tabsHeight = 40.0f;
    const float rowsStart = 52.0f;
    const float rowHeight = 64.0f;
}

PostQueueScreen::PostQueueScreen(AppContext& context)
    : Screen(context, "Drafts and scheduled"), activeTab(0), knownPosts(-1), knownFlags(-1), dirty(true)
{
}

void PostQueueScreen::onShow()
{
    rebuild();
}

void PostQueueScreen::onResize()
{
    scroll.setBounds(area);
}

Rectangle PostQueueScreen::tabRect(float top, int index) const
{
    float half = area.width / 2.0f;
    return Rectangle{ index * half, top, half, tabsHeight };
}

Rectangle PostQueueScreen::rowRect(float top, int index) const
{
    return Rectangle{ 0.0f, top + rowsStart + index * rowHeight, area.width, rowHeight };
}

void PostQueueScreen::rebuild()
{
    List<Post*> mine;
    app.posts.collectByAuthor(app.currentId(), mine);
    shown.clear();
    Time now = Time::now();
    for (int i = 0; i < mine.count(); i++)
    {
        Post* post = mine[i];
        if (activeTab == 0)
        {
            if (post->isDraft())
            {
                shown.add(post);
            }
        }
        else if (!post->isDraft() && post->hasRelease() && !post->isLiveAt(now))
        {
            shown.add(post);
        }
    }
    NewestOrder newest;
    newest.apply(shown);
    knownPosts = app.posts.count();
    knownFlags = app.posts.flagStamp();
    dirty = false;
}

std::string PostQueueScreen::stateOf(const Post& post) const
{
    if (post.isDraft())
    {
        return "Draft - started " + post.getCreatedAt().toLabel();
    }
    std::string moment = post.getReleaseTime().toDateString() + " " + post.getReleaseTime().toClockString();
    if (post.isCapsule())
    {
        return "Time capsule - opens " + moment;
    }
    return "Scheduled for " + moment;
}

void PostQueueScreen::updateContent()
{
    if (dirty || app.posts.count() != knownPosts || app.posts.flagStamp() != knownFlags)
    {
        rebuild();
    }
    scroll.setContentHeight(rowsStart + shown.count() * rowHeight + 24.0f);
    scroll.update();
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    float top = scroll.getBounds().y - scroll.scrollY();
    scroll.beginInput();
    int picked = 0;
    for (int i = 0; i < 2; i++)
    {
        if (i != activeTab && Viewport::over(tabRect(top, i)))
        {
            activeTab = i;
            dirty = true;
        }
    }
    for (int i = 0; i < shown.count() && !dirty; i++)
    {
        if (Viewport::over(rowRect(top, i)))
        {
            picked = shown[i]->getId();
        }
    }
    scroll.endInput();
    if (picked != 0)
    {
        Links::openPost(app, navigator(), picked);
    }
}

void PostQueueScreen::drawContent() const
{
    Theme& theme = Theme::get();
    float top = scroll.getBounds().y - scroll.scrollY();
    scroll.beginClip();
    const char* names[2] = { "Drafts", "Scheduled" };
    for (int i = 0; i < 2; i++)
    {
        Rectangle box = tabRect(top, i);
        Color ink = theme.subtext;
        if (i == activeTab)
        {
            ink = theme.text;
            DrawRectangle(static_cast<int>(box.x + box.width / 2.0f - 40.0f), static_cast<int>(top + tabsHeight - 2.0f), 80, 2, theme.accent);
        }
        Painter::textCentered(names[i], box, 16.0f, ink);
    }
    DrawRectangle(0, static_cast<int>(top + tabsHeight), static_cast<int>(area.width), 1, theme.border);
    for (int i = 0; i < shown.count(); i++)
    {
        Rectangle row = rowRect(top, i);
        if (Viewport::over(row))
        {
            DrawRectangleRec(row, Fade(theme.border, 0.4f));
        }
        std::string preview = TextParser::withoutMarks(shown[i]->getPreview());
        if (preview.empty())
        {
            preview = shown[i]->getTypeName() + " post";
        }
        Painter::text(Painter::fitted(preview, 16.0f, area.width - 32.0f), 16.0f, row.y + 12.0f, 16.0f, theme.text);
        Color ink = theme.subtext;
        if (shown[i]->isCapsule())
        {
            ink = theme.accent;
        }
        Painter::text(Painter::fitted(stateOf(*shown[i]), 13.0f, area.width - 32.0f), 16.0f, row.y + 38.0f, 13.0f, ink);
        DrawRectangle(16, static_cast<int>(row.y + rowHeight - 1.0f), static_cast<int>(area.width - 32.0f), 1, theme.border);
    }
    scroll.endClip();
    scroll.draw();
    if (shown.isEmpty())
    {
        std::string empty = "No drafts yet";
        if (activeTab == 1)
        {
            empty = "Nothing scheduled";
        }
        Painter::textCentered(empty, Rectangle{ 0.0f, area.y + 120.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}
