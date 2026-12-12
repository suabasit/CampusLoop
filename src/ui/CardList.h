#pragma once
#include "core/List.h"
#include "ui/AppContext.h"
#include "ui/cards/PostCard.h"

class ScreenManager;

class CardList
{
private:
    List<PostCard*> cards;

    CardList(const CardList& other) = delete;
    CardList& operator=(const CardList& other) = delete;

public:
    CardList();
    ~CardList();

    void clear();
    void fill(AppContext& app, ScreenManager& nav, const List<Post*>& posts);
    int count() const;
    float measure(float width);
    void update(Rectangle view, float scrollY);
    void draw(Rectangle view, float scrollY) const;
};