#pragma once
#include "raylib.h"
#include "core/List.h"
#include "ui/AppContext.h"
#include "ui/actions/PostAction.h"

class ScreenManager;

class ContextMenu
{
private:
    bool open;
    AppContext* app;
    int postId;
    List<const PostAction*> items;
    Vector2 anchor;

    ContextMenu(const ContextMenu& other) = delete;
    ContextMenu& operator=(const ContextMenu& other) = delete;

    Rectangle boxRect() const;
    Rectangle rowRect(int index) const;

public:
    ContextMenu();

    void show(AppContext& context, int id, const List<const PostAction*>& actions, Vector2 at);
    void close();
    bool isOpen() const;

    void update(ScreenManager& nav);
    void draw() const;
};
