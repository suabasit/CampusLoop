#include "ui/AppContext.h"

AppContext::AppContext(Config& configRef, UserManager& userRef, PostManager& postRef, ChatManager& chatRef, NotificationManager& noteRef, RelationManager& relationRef, GroupManager& groupRef, ReportManager& reportRef, SearchHistory& historyRef, UsageClock& clockRef, ImageStore& imageRef, EventBus& busRef, UndoManager& undoRef, InteractionService& actionRef, VisibilityService& ruleRef, Session& sessionRef, StoryManager& storyRef)
    : quit(false), skipFinalSave(false), tabRequest(-1), config(configRef), users(userRef), posts(postRef), chats(chatRef), notes(noteRef),
    relations(relationRef), groups(groupRef), reports(reportRef), history(historyRef), clock(clockRef), images(imageRef), bus(busRef), undo(undoRef), actions(actionRef),
    rules(ruleRef), session(sessionRef), stories(storyRef), remote(nullptr)
{
}

Account* AppContext::currentUser() const
{
    return users.findById(session.getCurrentId());
}

int AppContext::currentId() const
{
    return session.getCurrentId();
}

void AppContext::requestQuit()
{
    quit = true;
}

bool AppContext::quitRequested() const
{
    return quit;
}

void AppContext::requestTab(int index)
{
    tabRequest = index;
}

int AppContext::takeTabRequest()
{
    int result = tabRequest;
    tabRequest = -1;
    return result;
}

void AppContext::requestRestoreQuit()
{
    skipFinalSave = true;
    quit = true;
}

bool AppContext::shouldSkipFinalSave() const
{
    return skipFinalSave;
}