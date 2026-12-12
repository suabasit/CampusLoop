#include "ui/DesktopAlertListener.h"
#include "models/NotificationFactory.h"
#include "services/CalmMode.h"
#include "core/Exceptions.h"
#include "raylib.h"

DesktopAlertListener::DesktopAlertListener(const UserManager& userManager, const Session& activeSession, const Config& settings, DesktopNotifier& desktop)
    : users(userManager), session(activeSession), config(settings), notifier(desktop), lastActor(0), lastTime(-10.0)
{
}

bool DesktopAlertListener::isOn(const Config& settings)
{
    return settings.getInt("desktopAlerts", 1) == 1;
}

void DesktopAlertListener::setOn(Config& settings, bool value)
{
    if (value)
    {
        settings.setInt("desktopAlerts", 1);
    }
    else
    {
        settings.setInt("desktopAlerts", 0);
    }
}

bool DesktopAlertListener::wanted(const Event& event) const
{
    if (!notifier.isRunning() || !isOn(config))
    {
        return false;
    }
    if (!session.isSignedIn())
    {
        return false;
    }
    int target = event.getTargetUserId();
    if (target <= 0 || target == event.getActorId() || !session.isOpen(target))
    {
        return false;
    }
    if (IsWindowFocused())
    {
        return false;
    }
    if (CalmMode::isQuietNow(config))
    {
        return false;
    }
    return true;
}

std::string DesktopAlertListener::textFor(const Event& event) const
{
    Account* actor = users.findById(event.getActorId());
    std::string name = "Someone";
    if (actor != nullptr)
    {
        name = actor->getDisplayName();
    }
    if (event.getKind() == EventMessage)
    {
        return "New message from " + name;
    }
    Notification* notification = nullptr;
    try
    {
        notification = NotificationFactory::fromEvent(event);
    }
    catch (const AppException&)
    {
        return "";
    }
    if (notification == nullptr)
    {
        return "";
    }
    std::string text = notification->describe(name);
    delete notification;
    return text;
}

void DesktopAlertListener::onEvent(const Event& event)
{
    if (!wanted(event))
    {
        return;
    }
    double now = GetTime();
    if (event.getKind() == EventMessage && event.getActorId() == lastActor && now - lastTime < 1.0)
    {
        return;
    }
    std::string text = textFor(event);
    if (text.empty())
    {
        return;
    }
    std::string heading = "CampusLoop";
    int target = event.getTargetUserId();
    if (target != session.getCurrentId())
    {
        Account* owner = users.findById(target);
        if (owner != nullptr)
        {
            heading = "CampusLoop - @" + owner->getUsername();
        }
    }
    notifier.show(heading, text);
    lastActor = event.getActorId();
    lastTime = now;
}
