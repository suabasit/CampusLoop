#pragma once
#include "core/EventListener.h"
#include "ui/AppContext.h"

class InboxWatcher : public EventListener
{
private:
    AppContext& app;
    int notifications;
    int messages;

    InboxWatcher(const InboxWatcher& other) = delete;
    InboxWatcher& operator=(const InboxWatcher& other) = delete;

public:
    explicit InboxWatcher(AppContext& context);
    ~InboxWatcher();

    void onEvent(const Event& event) override;
    void refresh();
    int unreadNotifications() const;
    int unreadMessages() const;
};