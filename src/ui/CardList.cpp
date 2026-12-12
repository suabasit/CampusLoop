#include "ui/CardList.h"
#include "ui/cards/PostCardFactory.h"

namespace
{
    const float cardGap = 8.0f;
    const float topSpace = 8.0f;
}

CardList::CardList()
{
}

CardList::~CardList()
{
    clear();
}

void CardList::clear()
{
    for (int i = 0; i < cards.count(); i++)
    {
        delete cards[i];
    }
    cards.clear();
}

void CardList::fill(AppContext& app, ScreenManager& nav, const List<Post*>& posts)
{
    clear();
    for (int i = 0; i < posts.count(); i++)
    {
        cards.add(PostCardFactory::create(app, nav, *posts[i]));
    }
}

int CardList::count() const
{
    return cards.count();
}

float CardList::measure(float width)
{
    float total = topSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        total = total + cards[i]->measure(width) + cardGap;
    }
    return total + 16.0f;
}

void CardList::update(Rectangle view, float scrollY)
{
    float y = view.y - scrollY + topSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        float height = cards[i]->getHeight();
        if (y + height >= view.y && y <= view.y + view.height)
        {
            cards[i]->setTop(y);
            cards[i]->update();
        }
        y = y + height + cardGap;
    }
}

void CardList::draw(Rectangle view, float scrollY) const
{
    float y = view.y - scrollY + topSpace;
    for (int i = 0; i < cards.count(); i++)
    {
        float height = cards[i]->getHeight();
        if (y + height >= view.y && y <= view.y + view.height)
        {
            cards[i]->setTop(y);
            cards[i]->draw();
        }
        y = y + height + cardGap;
    }
}