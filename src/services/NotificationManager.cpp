#include "services/NotificationManager.h"
#include "services/FileManager.h"
#include "models/NotificationFactory.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace
{
    const int fileVersion = 1;
}

NotificationManager::NotificationManager()
    : changed(false)
{
}

NotificationManager::~NotificationManager()
{
    clearAll();
}

void NotificationManager::clearAll()
{
    for (int i = 0; i < items.count(); i++)
    {
        delete items[i];
    }
    items.clear();
}

void NotificationManager::onEvent(const Event& event)
{
    try
    {
        Notification* notification = NotificationFactory::fromEvent(event);
        if (notification != nullptr)
        {
            add(notification);
        }
    }
    catch (const ValidationException& problem)
    {
        std::cerr << "Notification skipped: " << problem.what() << std::endl;
    }
}

void NotificationManager::load()
{
    clearAll();
    changed = false;
    if (!FileManager::exists("notifications.dat"))
    {
        return;
    }

    std::string bytes = FileManager::readData("notifications.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open notifications.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("notifications.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        Notification* notification = NotificationFactory::createEmpty(tag);
        try
        {
            std::istringstream stream(block, std::ios::binary);
            notification->read(stream);
        }
        catch (...)
        {
            delete notification;
            throw;
        }
        items.add(notification);
    }
}

void NotificationManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("notifications.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open notifications.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, items.count());
    for (int i = 0; i < items.count(); i++)
    {
        BinaryIO::writeRecord(out, items[i]->getTypeTag(), *items[i]);
    }
    out.close();
    FileManager::commit("notifications.dat");
    changed = false;
}

void NotificationManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void NotificationManager::markChanged()
{
    changed = true;
}

int NotificationManager::count() const
{
    return items.count();
}

Notification* NotificationManager::at(int index) const
{
    return items[index];
}

void NotificationManager::add(Notification* notification)
{
    if (notification == nullptr)
    {
        throw ValidationException("There is no notification to add");
    }
    items.add(notification);
    changed = true;
}

void NotificationManager::collectFor(int userId, List<Notification*>& result) const
{
    for (int i = items.count() - 1; i >= 0; i--)
    {
        if (items[i]->getRecipientId() == userId)
        {
            result.add(items[i]);
        }
    }
}

int NotificationManager::unreadCountFor(int userId) const
{
    int total = 0;
    for (int i = 0; i < items.count(); i++)
    {
        if (items[i]->getRecipientId() == userId && !items[i]->isRead())
        {
            total++;
        }
    }
    return total;
}

bool NotificationManager::markRead(int notificationId)
{
    for (int i = 0; i < items.count(); i++)
    {
        if (items[i]->getId() == notificationId)
        {
            if (!items[i]->isRead())
            {
                items[i]->markRead();
                changed = true;
            }
            return true;
        }
    }
    return false;
}

void NotificationManager::markAllRead(int userId)
{
    for (int i = 0; i < items.count(); i++)
    {
        if (items[i]->getRecipientId() == userId && !items[i]->isRead())
        {
            items[i]->markRead();
            changed = true;
        }
    }
}

void NotificationManager::clearFor(int userId)
{
    for (int i = items.count() - 1; i >= 0; i--)
    {
        if (items[i]->getRecipientId() == userId)
        {
            delete items[i];
            items.removeAt(i);
            changed = true;
        }
    }
}

void NotificationManager::removeAboutPost(int postId)
{
    for (int i = items.count() - 1; i >= 0; i--)
    {
        if (items[i]->getTargetKind() == TargetPost && items[i]->getTargetId() == postId)
        {
            delete items[i];
            items.removeAt(i);
            changed = true;
        }
    }
}

void NotificationManager::removeInvolving(int userId)
{
    for (int i = items.count() - 1; i >= 0; i--)
    {
        if (items[i]->getRecipientId() == userId || items[i]->getActorId() == userId)
        {
            delete items[i];
            items.removeAt(i);
            changed = true;
        }
    }
}


Notification* NotificationManager::findById(int id) const
{
    for (int i = 0; i < items.count(); i++)
    {
        if (items[i]->getId() == id)
        {
            return items[i];
        }
    }
    return nullptr;
}

void NotificationManager::removeBetween(int first, int second)
{
    for (int i = items.count() - 1; i >= 0; i--)
    {
        int recipient = items[i]->getRecipientId();
        int actor = items[i]->getActorId();
        bool match = false;
        if (recipient == first && actor == second)
        {
            match = true;
        }
        if (recipient == second && actor == first)
        {
            match = true;
        }
        if (match)
        {
            delete items[i];
            items.removeAt(i);
            changed = true;
        }
    }
}