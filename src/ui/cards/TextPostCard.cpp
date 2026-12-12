#include "ui/cards/TextPostCard.h"
#include "ui/RichText.h"
#include "core/Theme.h"

TextPostCard::TextPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

bool TextPostCard::showsCaption() const
{
    return false;
}

float TextPostCard::bodyHeight(float width) const
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return 0.0f;
    }
    return RichText::height(post->getCaption(), width - 24.0f, 18.0f, 5.0f) + 12.0f;
}

void TextPostCard::drawBody(Rectangle area) const
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    RichText::draw(post->getCaption(), 12.0f, area.y + 2.0f, area.width - 24.0f, 18.0f, 5.0f, theme.text, theme.accent);
}

bool TextPostCard::updateBody(Rectangle area, bool pressed)
{
    if (!pressed)
    {
        return false;
    }
    Post* post = findPost();
    if (post == nullptr)
    {
        return false;
    }
    return linkClicked(post->getCaption(), 12.0f, area.y + 2.0f, area.width - 24.0f, 18.0f, 5.0f);
}