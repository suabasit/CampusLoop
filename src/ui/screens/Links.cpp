#include "ui/screens/Links.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/ProfileScreen.h"
#include "ui/screens/SocietyScreen.h"
#include "ui/screens/CampusScreen.h"
#include "ui/screens/StudyGroupScreen.h"
#include "ui/screens/ChatScreen.h"
#include "ui/screens/TagScreen.h"
#include "core/Exceptions.h"

void Links::openPost(AppContext& app, ScreenManager& nav, int postId)
{
    nav.push(new PostDetailScreen(app, postId));
}

void Links::openProfile(AppContext& app, ScreenManager& nav, int userId)
{
    Account* user = app.users.findById(userId);
    if (user == nullptr)
    {
        nav.say("That account no longer exists");
        return;
    }
    if (user->getTypeTag() == TypeSociety)
    {
        nav.push(new SocietyScreen(app, userId));
        return;
    }
    nav.push(new ProfileScreen(app, userId, false));
}

void Links::openChat(AppContext& app, ScreenManager& nav, int otherId)
{
    try
    {
        Chat* chat = app.actions.openChat(app.currentId(), otherId);
        nav.push(new ChatScreen(app, chat->getId()));
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}

void Links::openTag(AppContext& app, ScreenManager& nav, const std::string& tag)
{
    nav.push(new TagScreen(app, tag));
}

void Links::openCampus(AppContext& app, ScreenManager& nav)
{
    nav.push(new CampusScreen(app));
}

void Links::openGroup(AppContext& app, ScreenManager& nav, int groupId)
{
    nav.push(new StudyGroupScreen(app, groupId));
}

void Links::openToken(AppContext& app, ScreenManager& nav, const std::string& token)
{
    if (token.length() < 2)
    {
        return;
    }
    if (token.rfind("http://", 0) == 0 || token.rfind("https://", 0) == 0)
    {
        OpenURL(token.c_str());
        nav.say("Opening the link in your browser");
        return;
    }
    if (token[0] == '#')
    {
        openTag(app, nav, token.substr(1));
        return;
    }
    Account* user = app.users.findByUsername(token.substr(1));
    if (user == nullptr)
    {
        nav.say("No account named " + token);
        return;
    }
    openProfile(app, nav, user->getId());
}