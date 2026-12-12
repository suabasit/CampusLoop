#include "ui/cards/NoticePostCard.h"
#include "ui/Painter.h"
#include "ui/RichText.h"
#include "core/Theme.h"
#include "models/NoticePost.h"
#include "ui/screens/Links.h"
#include "ui/Viewport.h"

NoticePostCard::NoticePostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

bool NoticePostCard::showsCaption() const
{
    return false;
}

float NoticePostCard::bodyHeight(float width) const
{
    NoticePost* post = static_cast<NoticePost*>(findPost());
    if (post == nullptr)
    {
        return 0.0f;
    }
    float inner = width - 24.0f - 28.0f;
    float titleHeight = RichText::height(post->getTitle(), inner, 20.0f, 4.0f);
    float textHeight = RichText::height(post->getCaption(), inner, 16.0f, 4.0f);
    return 8.0f + 40.0f + titleHeight + 6.0f + textHeight + 16.0f;
}

void NoticePostCard::drawBody(Rectangle area) const
{
    NoticePost* post = static_cast<NoticePost*>(findPost());
    if (post == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    Rectangle panel = Rectangle{ 12.0f, area.y + 4.0f, area.width - 24.0f, area.height - 8.0f };
    Painter::roundRect(panel, 12.0f, Fade(theme.accent, 0.12f));

    Painter::icon("megaphone", Rectangle{ panel.x + 14.0f, panel.y + 10.0f, 22.0f, 22.0f }, theme.accent);
    Painter::text("NOTICE", panel.x + 44.0f, panel.y + 14.0f, 14.0f, theme.accent);

    float inner = panel.width - 28.0f;
    float y = panel.y + 40.0f;
    float titleHeight = Painter::drawWrapped(post->getTitle(), panel.x + 14.0f, y, inner, 20.0f, theme.text, 4.0f);
    RichText::draw(post->getCaption(), panel.x + 14.0f, y + titleHeight + 6.0f, inner, 16.0f, 4.0f, theme.text, theme.accent);
}

bool NoticePostCard::updateBody(Rectangle area, bool pressed)
{
    if (!pressed)
    {
        return false;
    }
    NoticePost* post = static_cast<NoticePost*>(findPost());
    if (post == nullptr)
    {
        return false;
    }
    float inner = area.width - 24.0f - 28.0f;
    float titleHeight = RichText::height(post->getTitle(), inner, 20.0f, 4.0f);
    float y = area.y + 4.0f + 40.0f + titleHeight + 6.0f;
    if (linkClicked(post->getCaption(), 26.0f, y, inner, 16.0f, 4.0f))
    {
        return true;
    }
    if (opensBoard() && Viewport::over(area))
    {
        Links::openCampus(app, nav);
        return true;
    }
    return false;
}