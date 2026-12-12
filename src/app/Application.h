#pragma once
#include <string>
#include "core/Session.h"
#include "core/EventBus.h"
#include "services/Config.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ChatManager.h"
#include "services/NotificationManager.h"
#include "services/RelationManager.h"
#include "services/ImageStore.h"
#include "services/ActivityLogger.h"
#include "services/UndoManager.h"
#include "services/BotService.h"
#include "services/VisibilityService.h"
#include "services/InteractionService.h"
#include "ui/AppContext.h"
#include "ui/screens/ScreenManager.h"
#include "services/GroupManager.h"
#include "services/ReportManager.h"
#include "services/SearchHistory.h"
#include "services/UsageClock.h"
#include "ui/ReminderListener.h"
#include "services/DigestListener.h"
#include "services/StoryManager.h"
#include "services/DesktopNotifier.h"
#include "ui/DesktopAlertListener.h"
#include "services/RemoteChatBridge.h"

class Application
{
private:
    Config config;
    UserManager users;
    PostManager posts;
    ChatManager chats;
    NotificationManager notes;
    RelationManager relations;
    GroupManager groups;
    ReportManager reports;
    StoryManager stories;
    SearchHistory history;
    ImageStore images;
    ActivityLogger logger;
    EventBus bus;
    UsageClock clock;
    UndoManager undo;
    BotService bots;
    InteractionService actions;
    VisibilityService rules;
    Session session;
    AppContext context;
    ScreenManager screens;
    ReminderListener reminders;
    DigestListener digest;
    DesktopNotifier desktop;
    DesktopAlertListener alerts;
    RemoteChatBridge remote;

    std::string startupError;
    bool dataLoaded;
    bool showLayout;
    double nextSave;
    std::string savedSettings;
    bool reminderOpen;
    bool digestOpen;
    bool announced;

    Application(const Application& other) = delete;
    Application& operator=(const Application& other) = delete;

    void loadConfig();
    void openWindow();
    void loadData();
    void handleKeys();
    void runServices();
    void start();
    void storeSettings();
    void saveSettingsIfChanged();
    void autoSave();
    void drawOverlays() const;
    void closeDown();
    void loadReminder();
    void checkReminder();
    void checkDigest();

public:
    Application();

    void run();
    bool frame();
};
