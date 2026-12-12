#include "ui/screens/ChatListScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ChatScreen.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "core/TextParser.h"
#include "ui/Viewport.h"
#include "core/Theme.h"

namespace
{
    const float rowHeight = 72.0f;
    const float stripHeight = 48.0f;
}

ChatListScreen::ChatListScreen(AppContext& context)
    : Screen(context, "Messages"), tab(0), requestCount(0), knownChats(-1), knownMessages(-1)
{
    tabButtons[0].setLabel("Chats");
    tabButtons[1].setLabel("Requests");
}

void ChatListScreen::onShow()
{
    rebuild();
}

void ChatListScreen::onResize()
{
    float half = (area.width - 24.0f - 8.0f) / 2.0f;
    tabButtons[0].setBounds(Rectangle{ 12.0f, area.y + 7.0f, half, 34.0f });
    tabButtons[1].setBounds(Rectangle{ 12.0f + half + 8.0f, area.y + 7.0f, half, 34.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + stripHeight, area.width, area.height - stripHeight });
}

void ChatListScreen::rebuild()
{
    chatIds.clear();
    requestCount = 0;
    int me = app.currentId();
    List<Chat*> mine;
    app.chats.collectFor(me, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        Chat* chat = mine[i];
        if (chat->messageCount() == 0)
        {
            continue;
        }
        int otherId = chat->otherUser(me);
        if (app.users.findById(otherId) == nullptr)
        {
            continue;
        }
        if (!app.rules.canSeePerson(me, otherId))
        {
            continue;
        }
        bool request = app.rules.isMessageRequest(me, *chat);
        if (request)
        {
            requestCount++;
        }
        if (request == (tab == 1))
        {
            chatIds.add(chat->getId());
        }
    }
    knownChats = app.chats.count();
    knownMessages = app.chats.messageTotal();
    if (requestCount > 0)
    {
        tabButtons[1].setLabel("Requests (" + std::to_string(requestCount) + ")");
    }
    else
    {
        tabButtons[1].setLabel("Requests");
    }
}

void ChatListScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < chatIds.count(); i++)
    {
        Rectangle row = Rectangle{ 0.0f, y, area.width, rowHeight };
        if (Viewport::over(row))
        {
            navigator().push(new ChatScreen(app, chatIds[i]));
            return;
        }
        y = y + rowHeight;
    }
}

void ChatListScreen::updateContent()
{
    if (app.chats.count() != knownChats || app.chats.messageTotal() != knownMessages)
    {
        rebuild();
    }
    for (int i = 0; i < 2; i++)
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
    scroll.setContentHeight(chatIds.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void ChatListScreen::drawContent() const
{
    Theme& theme = Theme::get();
    int me = app.currentId();
    Rectangle view = scroll.getBounds();

    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(stripHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + stripHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    tabButtons[0].draw();
    tabButtons[1].draw();

    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < chatIds.count(); i++)
    {
        Chat* chat = app.chats.findById(chatIds[i]);
        if (chat != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            Account* other = app.users.findById(chat->otherUser(me));
            std::string name = "Deleted user";
            std::string file = "";
            if (other != nullptr)
            {
                name = other->getDisplayName();
                file = other->getAvatarName();
            }
            int unread = chat->unreadCountFor(me);

            Avatar face(app.images);
            face.setBounds(Rectangle{ 12.0f, y + 12.0f, 48.0f, 48.0f });
            face.setSource(file, name);
            face.setMaskColor(theme.background);
            face.draw();

            std::string when = chat->getLastActivity().toLabel();
            float whenWidth = Painter::width(when, 12.0f);
            Painter::text(when, area.width - 14.0f - whenWidth, y + 14.0f, 12.0f, theme.subtext);

            Painter::text(Painter::fitted(name, 16.0f, area.width - 150.0f, true), 72.0f, y + 14.0f, 16.0f, theme.text, true);
            Color summaryColor = theme.subtext;
            if (unread > 0)
            {
                summaryColor = theme.text;
            }
            Painter::text(Painter::fitted(TextParser::withoutMarks(chat->getSummary()), 14.0f, area.width - 130.0f), 72.0f, y + 38.0f, 14.0f, summaryColor);
            Painter::badge(Vector2{ area.width - 26.0f, y + 46.0f }, unread, theme.accent);
            DrawRectangle(72, static_cast<int>(y + rowHeight) - 1, static_cast<int>(area.width) - 72, 1, theme.border);
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (chatIds.isEmpty() && tab == 0)
    {
        Painter::textCentered("No conversations yet", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Open a profile and tap Message", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
    if (chatIds.isEmpty() && tab == 1)
    {
        Painter::textCentered("No message requests", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Messages from people you don't follow wait here", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}
