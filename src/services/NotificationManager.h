#pragma once
#include "core/List.h"
#include "core/EventListener.h"
#include "models/Notification.h"

class NotificationManager : public EventListener
{
private:
    List<Notification*> items;
    bool changed;

    NotificationManager(const NotificationManager& other) = delete;
    NotificationManager& operator=(const NotificationManager& other) = delete;

    void clearAll();

public:
    NotificationManager();
    ~NotificationManager();

    void onEvent(const Event& event) override;

    void load();
    void save();
    void saveIfChanged();
    void markChanged();

    int count() const;
    Notification* at(int index) const;
    void add(Notification* notification);

    void collectFor(int userId, List<Notification*>& result) const;
    int unreadCountFor(int userId) const;
    bool markRead(int notificationId);
    void markAllRead(int userId);
    void clearFor(int userId);
    void removeAboutPost(int postId);
    void removeInvolving(int userId);
    Notification* findById(int id) const;
    void removeBetween(int first, int second);
};
