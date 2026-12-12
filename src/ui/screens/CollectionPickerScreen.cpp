#include "ui/screens/CollectionPickerScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float stripHeight = 56.0f;
    const float rowHeight = 60.0f;
}

CollectionPickerScreen::CollectionPickerScreen(AppContext& context, int id)
    : Screen(context, "Save to collection"), postId(id), createButton("Create", ButtonFilled), knownSaved(-1)
{
    nameBox.setPlaceholder("New collection name");
    nameBox.setMaxLength(30);
}

void CollectionPickerScreen::onShow()
{
    rebuild();
}

void CollectionPickerScreen::onResize()
{
    nameBox.setBounds(Rectangle{ 12.0f, area.y + 8.0f, area.width - 24.0f - 8.0f - 84.0f, 40.0f });
    createButton.setBounds(Rectangle{ area.width - 12.0f - 84.0f, area.y + 8.0f, 84.0f, 40.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight });
}

void CollectionPickerScreen::rebuild()
{
    ids.clear();
    List<Collection*> mine;
    app.groups.collectCollections(app.currentId(), mine);
    if (mine.isEmpty() || !mine[0]->isMainList())
    {
        ids.add(0);
    }
    for (int i = 0; i < mine.count(); i++)
    {
        ids.add(mine[i]->getId());
    }
    knownSaved = app.groups.savedVersion();
}

bool CollectionPickerScreen::rowHasPost(int index) const
{
    if (ids[index] == 0)
    {
        return app.groups.isSaved(app.currentId(), postId);
    }
    Collection* collection = app.groups.findCollection(ids[index]);
    if (collection == nullptr)
    {
        return false;
    }
    return collection->hasPost(postId);
}

void CollectionPickerScreen::toggleRow(int index)
{
    try
    {
        Collection* collection = app.groups.findCollection(ids[index]);
        if (ids[index] == 0 || (collection != nullptr && collection->isMainList()))
        {
            app.actions.toggleSave(app.currentId(), postId);
        }
        else
        {
            app.actions.toggleInCollection(app.currentId(), postId, ids[index]);
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
    rebuild();
}

void CollectionPickerScreen::createNow()
{
    try
    {
        Collection* made = app.actions.createCollection(app.currentId(), nameBox.getText(), postId);
        nameBox.clear();
        navigator().say("Saved to " + made->getName());
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
    rebuild();
}

void CollectionPickerScreen::updateContent()
{
    if (app.posts.findById(postId) == nullptr)
    {
        navigator().pop();
        return;
    }
    if (app.groups.savedVersion() != knownSaved)
    {
        rebuild();
    }
    nameBox.update();
    createButton.update();
    if (createButton.wasClicked() || nameBox.wasSubmitted())
    {
        createNow();
        return;
    }

    scroll.setContentHeight(ids.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    float y = scroll.getBounds().y - scroll.scrollY() + 8.0f;
    int tapped = -1;
    for (int i = 0; i < ids.count(); i++)
    {
        if (Viewport::over(Rectangle{ 0.0f, y, area.width, rowHeight }))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                tapped = i;
            }
        }
        y = y + rowHeight;
    }
    scroll.endInput();
    if (tapped != -1)
    {
        toggleRow(tapped);
    }
}

void CollectionPickerScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    nameBox.draw();
    createButton.draw();

    Rectangle view = scroll.getBounds();
    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < ids.count(); i++)
    {
        std::string name = "All saved";
        int count = 0;
        Collection* collection = app.groups.findCollection(ids[i]);
        if (collection != nullptr)
        {
            name = collection->getName();
            count = collection->postCount();
        }
        Painter::icon("bookmark", Rectangle{ 18.0f, y + 18.0f, 24.0f, 24.0f }, theme.accent);
        Painter::text(Painter::fitted(name, 17.0f, area.width - 130.0f, true), 58.0f, y + 12.0f, 17.0f, theme.text, true);
        std::string line = std::to_string(count) + " posts";
        if (count == 1)
        {
            line = "1 post";
        }
        Painter::text(line, 58.0f, y + 34.0f, 13.0f, theme.subtext);

        Rectangle box = Rectangle{ area.width - 44.0f, y + 18.0f, 24.0f, 24.0f };
        if (rowHasPost(i))
        {
            Painter::roundRect(box, 6.0f, theme.accent);
            Painter::icon("check", Rectangle{ box.x + 3.0f, box.y + 3.0f, 18.0f, 18.0f }, WHITE);
        }
        else
        {
            Painter::roundOutline(box, 6.0f, theme.border, theme.surface, 1.5f);
        }
        DrawRectangle(58, static_cast<int>(y + rowHeight) - 1, static_cast<int>(area.width) - 58, 1, theme.border);
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();
}
