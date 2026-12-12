#include "ui/screens/CampusScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/Painter.h"
#include "services/NewestOrder.h"
#include "models/EventPost.h"
#include "core/Theme.h"

namespace
{
    const float stripHeight = 48.0f;

    bool comesBefore(const EventPost& first, const EventPost& second)
    {
        if (first.hasEnded() != second.hasEnded())
        {
            return !first.hasEnded();
        }
        if (first.hasEnded())
        {
            return first.getStartsAt() > second.getStartsAt();
        }
        return first.getStartsAt() < second.getStartsAt();
    }
}

CampusScreen::CampusScreen(AppContext& context)
    : Screen(context, "Campus board"), tab(0), knownPostCount(-1), layoutWidth(-1.0f), dirty(true)
{
    tabButtons[0].setLabel("Notices");
    tabButtons[1].setLabel("Events");
    tabButtons[2].setLabel("Lost & Found");
}

void CampusScreen::onShow()
{
    rebuild();
}

void CampusScreen::onResize()
{
    float each = (area.width - 24.0f - 16.0f) / 3.0f;
    for (int i = 0; i < tabCount; i++)
    {
        tabButtons[i].setBounds(Rectangle{ 12.0f + i * (each + 8.0f), area.y + 7.0f, each, 34.0f });
    }
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight });
}

void CampusScreen::rebuild()
{
    unsigned char wanted = PostTypeNotice;
    if (tab == 1)
    {
        wanted = PostTypeEvent;
    }
    else if (tab == 2)
    {
        wanted = PostTypeLostFound;
    }
    int me = app.currentId();
    List<Post*> found;
    for (int i = 0; i < app.posts.count(); i++)
    {
        Post* post = app.posts.at(i);
        if (post->getTypeTag() == wanted && app.rules.showInFeed(me, *post))
        {
            found.add(post);
        }
    }
    if (tab == 1)
    {
        sortEvents(found);
    }
    else
    {
        NewestOrder newest;
        newest.apply(found);
    }
    list.fill(app, navigator(), found);
    knownPostCount = app.posts.count();
    dirty = true;
}

void CampusScreen::sortEvents(List<Post*>& events)
{
    for (int i = 1; i < events.count(); i++)
    {
        Post* current = events[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(*static_cast<EventPost*>(current), *static_cast<EventPost*>(events[j])))
        {
            events[j + 1] = events[j];
            j--;
        }
        events[j + 1] = current;
    }
}

void CampusScreen::updateContent()
{
    if (app.posts.count() != knownPostCount)
    {
        rebuild();
    }
    for (int i = 0; i < tabCount; i++)
    {
        if (i == tab)
        {
            tabButtons[i].setStyle(ButtonFilled);
        }
        else
        {
            tabButtons[i].setStyle(ButtonOutline);
        }
        tabButtons[i].update();
        if (tabButtons[i].wasClicked() && i != tab)
        {
            tab = i;
            scroll.scrollToTop();
            rebuild();
            return;
        }
    }
    if (dirty || layoutWidth != area.width)
    {
        layoutWidth = area.width;
        scroll.setContentHeight(list.measure(area.width));
        dirty = false;
    }
    scroll.update();
    scroll.beginInput();
    list.update(scroll.getBounds(), scroll.scrollY());
    scroll.endInput();
}

void CampusScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    for (int i = 0; i < tabCount; i++)
    {
        tabButtons[i].draw();
    }

    scroll.beginClip();
    list.draw(scroll.getBounds(), scroll.scrollY());
    scroll.endClip();
    scroll.draw();

    if (list.count() == 0)
    {
        std::string message = "No notices yet";
        if (tab == 1)
        {
            message = "No events yet";
        }
        else if (tab == 2)
        {
            message = "No lost or found items";
        }
        Painter::textCentered(message, Rectangle{ 0.0f, area.y + stripHeight + 80.0f, area.width, 24.0f }, 18.0f, theme.subtext);
    }
}