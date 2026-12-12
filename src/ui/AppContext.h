#pragma once
#include "core/Session.h"
#include "core/EventBus.h"
#include "models/Account.h"
#include "services/Config.h"
#include "services/UserManager.h"
#include "services/PostManager.h"
#include "services/ChatManager.h"
#include "services/NotificationManager.h"
#include "services/RelationManager.h"
#include "services/GroupManager.h"
#include "services/ImageStore.h"
#include "services/UndoManager.h"
#include "services/VisibilityService.h"
#include "services/InteractionService.h"
#include "services/ReportManager.h"
#include "services/SearchHistory.h"
#include "services/UsageClock.h"
#include "services/StoryManager.h"

class RemoteChatBridge;

class AppContext
{
private:
    bool quit;
    bool skipFinalSave;
    int tabRequest;

public:
    Config& config;
    UserManager& users;
    PostManager& posts;
    ChatManager& chats;
    NotificationManager& notes;
    RelationManager& relations;
    GroupManager& groups;
    ReportManager& reports;
    SearchHistory& history;
    UsageClock& clock;
    ImageStore& images;
    EventBus& bus;
    UndoManager& undo;
    InteractionService& actions;
    VisibilityService& rules;
    Session& session;
    StoryManager& stories;
    RemoteChatBridge* remote;

    AppContext(Config& configRef, UserManager& userRef, PostManager& postRef, ChatManager& chatRef, NotificationManager& noteRef, RelationManager& relationRef, GroupManager& groupRef, ReportManager& reportRef, SearchHistory& historyRef, UsageClock& clockRef, ImageStore& imageRef, EventBus& busRef, UndoManager& undoRef, InteractionService& actionRef, VisibilityService& ruleRef, Session& sessionRef, StoryManager& storyRef);

    Account* currentUser() const;
    int currentId() const;
    void requestQuit();
    bool quitRequested() const;
    void requestTab(int index);
    int takeTabRequest();
    void requestRestoreQuit();
    bool shouldSkipFinalSave() const;
};