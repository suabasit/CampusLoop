#include "ui/screens/CollectionScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "services/NewestOrder.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float stripHeight = 52.0f;
    const int askDelete = 1;

    std::string titleFor(AppContext& context, int id)
    {
        Collection* collection = context.groups.findCollection(id);
        if (collection == nullptr)
        {
            return "Collection";
        }
        return collection->getName();
    }
}

CollectionScreen::CollectionScreen(AppContext& context, int id)
    : Screen(context, titleFor(context, id)), collectionId(id), deleteButton("Delete collection", ButtonOutline),
      knownSaved(-1), knownPosts(-1)
{
    deleteButton.setTint(Theme::get().danger);
}

float CollectionScreen::stripH() const
{
    Collection* collection = app.groups.findCollection(collectionId);
    if (collection == nullptr || collection->isMainList())
    {
        return 0.0f;
    }
    return stripHeight;
}

void CollectionScreen::onShow()
{
    rebuild();
}

void CollectionScreen::onResize()
{
    float strip = stripH();
    deleteButton.setBounds(Rectangle{ 12.0f, area.y + 7.0f, area.width - 24.0f, 38.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + strip, area.width, area.height - strip });
}

void CollectionScreen::rebuild()
{
    List<Post*> shown;
    Collection* collection = app.groups.findCollection(collectionId);
    if (collection != nullptr)
    {
        for (int i = 0; i < collection->postCount(); i++)
        {
            Post* post = app.posts.findById(collection->postIdAt(i));
            if (post != nullptr && app.rules.canSeePost(app.currentId(), *post))
            {
                shown.add(post);
            }
        }
    }
    NewestOrder newest;
    newest.apply(shown);
    grid.fill(app, navigator(), shown);
    knownSaved = app.groups.savedVersion();
    knownPosts = app.posts.count();
}

void CollectionScreen::updateContent()
{
    Collection* collection = app.groups.findCollection(collectionId);
    if (collection == nullptr || collection->getOwnerId() != app.currentId())
    {
        navigator().pop();
        return;
    }
    if (navigator().takeAnswer(askDelete) == 1)
    {
        try
        {
            app.actions.deleteCollection(app.currentId(), collectionId);
            navigator().say("Collection deleted");
            navigator().pop();
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return;
    }
    if (app.groups.savedVersion() != knownSaved || app.posts.count() != knownPosts)
    {
        rebuild();
    }

    if (stripH() > 0.0f)
    {
        deleteButton.update();
        if (deleteButton.wasClicked())
        {
            navigator().ask("Delete collection", "The posts stay in All saved.", askDelete, "Delete", "Cancel");
            return;
        }
    }

    scroll.setContentHeight(grid.height(area.width) + 24.0f);
    scroll.update();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        scroll.beginInput();
        int id = grid.hit(scroll.getBounds().y - scroll.scrollY(), area.width);
        scroll.endInput();
        if (id != 0)
        {
            Links::openPost(app, navigator(), id);
        }
    }
}

void CollectionScreen::drawContent() const
{
    Theme& theme = Theme::get();
    if (stripH() > 0.0f)
    {
        DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
        DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
        deleteButton.draw();
    }
    scroll.beginClip();
    grid.draw(scroll.getBounds().y - scroll.scrollY(), area.width);
    scroll.endClip();
    scroll.draw();
    if (grid.count() == 0)
    {
        Rectangle view = scroll.getBounds();
        Painter::textCentered("Nothing saved here yet", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Tap the bookmark on a post to save it", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}
