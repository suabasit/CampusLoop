#include "ui/InboxWatcher.h"

InboxWatcher::InboxWatcher(AppContext& context)
    : app(context), notifications(0), messages(0)
{
    app.bus.subscribe(this);
    app.chats.markDeliveredTo(app.currentId());
    refresh();
}

InboxWatcher::~InboxWatcher()
{
    app.bus.unsubscribe(this);
}

void InboxWatcher::onEvent(const Event& event)
{
    int me = app.currentId();
    if (event.getKind() == EventMessage && event.getTargetUserId() == me)
    {
        app.chats.markDeliveredTo(me);
    }
    refresh();
}

void InboxWatcher::refresh()
{
    int me = app.currentId();
    notifications = app.notes.unreadCountFor(me);
    messages = app.chats.unreadTotalFor(me);
}

int InboxWatcher::unreadNotifications() const
{
    return notifications;
}

int InboxWatcher::unreadMessages() const
{
    return messages;
}