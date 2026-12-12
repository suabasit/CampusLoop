#pragma once
#include <string>
#include "core/EventListener.h"
#include "core/Session.h"
#include "services/UserManager.h"
#include "services/Config.h"
#include "services/DesktopNotifier.h"

class DesktopAlertListener : public EventListener
{
private:
    const UserManager& users;
    const Session& session;
    const Config& config;
    DesktopNotifier& notifier;
    int lastActor;
    double lastTime;

    DesktopAlertListener(const DesktopAlertListener& other) = delete;
    DesktopAlertListener& operator=(const DesktopAlertListener& other) = delete;

    bool wanted(const Event& event) const;
    std::string textFor(const Event& event) const;

public:
    DesktopAlertListener(const UserManager& userManager, const Session& activeSession, const Config& settings, DesktopNotifier& desktop);

    void onEvent(const Event& event) override;

    static bool isOn(const Config& settings);
    static void setOn(Config& settings, bool value);
};
