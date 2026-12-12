#include "ui/screens/SettingsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/MainWindow.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/EditProfileScreen.h"
#include "ui/screens/FollowRequestsScreen.h"
#include "ui/screens/AddAccountScreen.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/Bot.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "ui/screens/CampusScreen.h"
#include "ui/screens/StudyGroupsScreen.h"
#include "ui/screens/AchievementsScreen.h"
#include "services/ExportService.h"
#include "ui/screens/ReportsScreen.h"
#include "services/BackupService.h"
#include "ui/screens/ArchivedPostsScreen.h"
#include "ui/screens/PostQueueScreen.h"
#include "services/CalmMode.h"
#include "ui/DesktopAlertListener.h"
#include "ui/screens/NetworkScreen.h"
#include "services/RemoteChatBridge.h"
#include "ui/screens/InsightsScreen.h"
#include "services/FileManager.h"
#include "core/Platform.h"

namespace
{
    const int rowHeaderKind = 0;
    const int rowTheme = 1;
    const int rowFullscreen = 2;
    const int rowBotDelay = 3;
    const int rowEdit = 4;
    const int rowRequests = 5;
    const int rowAddAccount = 6;
    const int rowSwitch = 7;
    const int rowLogout = 8;
    const int rowDelete = 9;
    const int rowAbout = 10;
    const int rowCampus = 11;
    const int rowGroups = 12;
    const int rowAchievements = 13;
    const int rowExport = 14;
    const int rowReports = 15;
    const int rowBackup = 16;
    const int rowRestore = 17;
    const int rowReminder = 18;
    const int rowArchived = 19;
    const int rowQueue = 20;
    const int rowCalm = 21;
    const int rowQuietStart = 22;
    const int rowQuietEnd = 23;
    const int rowDesktop = 24;
    const int rowNetwork = 25;
    const int rowInsights = 26;

    std::string hourText(int hour)
    {
        if (hour < 10)
        {
            return "0" + std::to_string(hour) + ":00";
        }
        return std::to_string(hour) + ":00";
    }
    const int askRestore = 2;

    const int askDelete = 1;
}

SettingsScreen::SettingsScreen(AppContext& context)
    : Screen(context, "Settings")
{
    botSlider.setRange(0.0f, 10.0f);
    reminderSlider.setRange(0.0f, 24.0f);
    quietStartSlider.setRange(0.0f, 23.0f);
    quietEndSlider.setRange(0.0f, 23.0f);
}

void SettingsScreen::onResize()
{
    scroll.setBounds(area);
}

void SettingsScreen::onShow()
{
    themeToggle.setOn(Theme::get().isDark());
    fullToggle.setOn(IsWindowFullscreen());
    for (int i = 0; i < app.users.count(); i++)
    {
        Bot* bot = dynamic_cast<Bot*>(app.users.at(i));
        if (bot != nullptr)
        {
            botSlider.setValue(static_cast<float>(bot->getReplyDelay()));
            break;
        }
    }
    reminderSlider.setValue(static_cast<float>(app.clock.getLimit() / 300));
    calmToggle.setOn(CalmMode::isOn(app.config));
    desktopToggle.setOn(DesktopAlertListener::isOn(app.config));
    QuietHours quiet = CalmMode::quietHours(app.config);
    quietStartSlider.setValue(static_cast<float>(quiet.getStart()));
    quietEndSlider.setValue(static_cast<float>(quiet.getEnd()));
    buildRows();
}

void SettingsScreen::buildRows()
{
    rowKinds.clear();
    rowParams.clear();

    rowKinds.add(rowHeaderKind);
    rowParams.add(0);
    rowKinds.add(rowTheme);
    rowParams.add(0);
    if (!Platform::isWeb())
    {
        rowKinds.add(rowFullscreen);
        rowParams.add(0);
    }
    if (DesktopNotifier::isSupported())
    {
        rowKinds.add(rowDesktop);
        rowParams.add(0);
    }

    rowKinds.add(rowHeaderKind);
    rowParams.add(1);
    rowKinds.add(rowBotDelay);
    rowParams.add(0);

    rowKinds.add(rowHeaderKind);
    rowParams.add(3);
    rowKinds.add(rowCampus);
    rowParams.add(0);
    rowKinds.add(rowGroups);
    rowParams.add(0);

    // Backups need real folders and chat links need sockets; a browser has neither.
    if (!Platform::isWeb())
    {
        rowKinds.add(rowHeaderKind);
        rowParams.add(4);
        rowKinds.add(rowBackup);
        rowParams.add(0);
        rowKinds.add(rowRestore);
        rowParams.add(0);
    }

    rowKinds.add(rowHeaderKind);
    rowParams.add(5);
    rowKinds.add(rowReminder);
    rowParams.add(0);

    rowKinds.add(rowHeaderKind);
    rowParams.add(6);
    rowKinds.add(rowCalm);
    rowParams.add(0);
    rowKinds.add(rowQuietStart);
    rowParams.add(0);
    rowKinds.add(rowQuietEnd);
    rowParams.add(0);

    if (!Platform::isWeb())
    {
        rowKinds.add(rowHeaderKind);
        rowParams.add(7);
        rowKinds.add(rowNetwork);
        rowParams.add(0);
    }

    rowKinds.add(rowHeaderKind);
    rowParams.add(2);
    rowKinds.add(rowEdit);
    rowParams.add(0);
    rowKinds.add(rowRequests);
    rowParams.add(0);
    rowKinds.add(rowArchived);
    rowParams.add(0);
    rowKinds.add(rowQueue);
    rowParams.add(0);
    rowKinds.add(rowInsights);
    rowParams.add(0);
    rowKinds.add(rowAchievements);
    rowParams.add(0);
    rowKinds.add(rowExport);
    rowParams.add(0);
    Account* viewer = app.currentUser();
    if (viewer != nullptr && viewer->canViewReports())
    {
        rowKinds.add(rowReports);
        rowParams.add(0);
    }
    rowKinds.add(rowAddAccount);
    rowParams.add(0);
    for (int i = 0; i < app.session.openCount(); i++)
    {
        int id = app.session.getOpenId(i);
        if (id != app.currentId() && app.users.findById(id) != nullptr)
        {
            rowKinds.add(rowSwitch);
            rowParams.add(id);
        }
    }
    rowKinds.add(rowLogout);
    rowParams.add(0);
    rowKinds.add(rowDelete);
    rowParams.add(0);
    rowKinds.add(rowAbout);
    rowParams.add(0);
}

float SettingsScreen::heightOf(int kind) const
{
    if (kind == rowHeaderKind)
    {
        return 40.0f;
    }
    if (kind == rowBotDelay || kind == rowReminder || kind == rowQuietStart || kind == rowQuietEnd)
    {
        return 78.0f;
    }
    return 56.0f;
}

float SettingsScreen::totalHeight() const
{
    float total = 16.0f;
    for (int i = 0; i < rowKinds.count(); i++)
    {
        total = total + heightOf(rowKinds[i]);
    }
    return total + 24.0f;
}

std::string SettingsScreen::textOf(int index) const
{
    int kind = rowKinds[index];
    int param = rowParams[index];
    if (kind == rowHeaderKind)
    {
        if (param == 0)
        {
            return "APPEARANCE";
        }
        if (param == 1)
        {
            return "PRACTICE PARTNER";
        }
        if (param == 3)
        {
            return "CAMPUS";
        }
        if (param == 4)
        {
            return "DATA";
        }
        if (param == 5)
        {
            return "USAGE";
        }
        if (param == 6)
        {
            return "CALM MODE";
        }
        if (param == 7)
        {
            return "TWO COMPUTERS";
        }
        return "ACCOUNT";
    }
    if (kind == rowTheme)
    {
        return "Dark theme";
    }
    if (kind == rowFullscreen)
    {
        return "Full screen";
    }
    if (kind == rowEdit)
    {
        return "Edit profile";
    }
    if (kind == rowArchived)
    {
        return "Archived posts";
    }
    if (kind == rowQueue)
    {
        return "Drafts and scheduled";
    }
    if (kind == rowNetwork)
    {
        if (app.remote != nullptr && app.remote->isConnected())
        {
            return "Chat with another computer (connected)";
        }
        return "Chat with another computer";
    }
    if (kind == rowCalm)
    {
        return "Calm mode";
    }
    if (kind == rowDesktop)
    {
        return "Desktop notifications";
    }
    if (kind == rowRequests)
    {
        List<int> ids;
        app.users.getPendingRequestsFor(app.currentId(), ids);
        if (ids.count() > 0)
        {
            return "Follow requests (" + std::to_string(ids.count()) + ")";
        }
        return "Follow requests";
    }
    if (kind == rowInsights)
    {
        return "Insights";
    }
    if (kind == rowAchievements)
    {
        return "Achievements and streak";
    }
    if (kind == rowExport)
    {
        return "Export profile summary";
    }
    if (kind == rowAddAccount)
    {
        return "Add another account";
    }
    if (kind == rowReports)
    {
        return "Reports queue (" + std::to_string(app.reports.count()) + ")";
    }
    if (kind == rowSwitch)
    {
        Account* other = app.users.findById(param);
        if (other != nullptr)
        {
            return "Switch to " + other->getDisplayName() + " (@" + other->getUsername() + ")";
        }
        return "Switch account";
    }
    if (kind == rowLogout)
    {
        return "Log out";
    }
    if (kind == rowDelete)
    {
        return "Delete account";
    }
    if (kind == rowCampus)
    {
        return "Campus board";
    }
    if (kind == rowGroups)
    {
        return "Study groups";
    }
    if (kind == rowBackup)
    {
        return "Back up data now";
    }
    if (kind == rowRestore)
    {
        return "Restore from backup";
    }
    return "About";
}

void SettingsScreen::applyBotDelay(int seconds)
{
    for (int i = 0; i < app.users.count(); i++)
    {
        Bot* bot = dynamic_cast<Bot*>(app.users.at(i));
        if (bot != nullptr)
        {
            bot->setReplyDelay(seconds);
        }
    }
    app.users.markChanged();
}

void SettingsScreen::applyReminder(int minutes)
{
    app.clock.setLimit(minutes * 60);
    app.config.setInt("reminderMinutes", minutes);
}

void SettingsScreen::switchAccount(int accountId)
{
    try
    {
        app.session.switchTo(accountId);
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
        return;
    }
    navigator().replaceAll(new MainWindow(app));
}

void SettingsScreen::leaveAccount()
{
    if (app.session.isSignedIn())
    {
        navigator().replaceAll(new MainWindow(app));
        return;
    }
    navigator().replaceAll(new LoginScreen(app));
}

void SettingsScreen::perform(int index)
{
    int kind = rowKinds[index];
    if (kind == rowEdit)
    {
        navigator().push(new EditProfileScreen(app));
    }
    else if (kind == rowQueue)
    {
        navigator().push(new PostQueueScreen(app));
    }
    else if (kind == rowNetwork)
    {
        navigator().push(new NetworkScreen(app));
    }
    else if (kind == rowArchived)
    {
        navigator().push(new ArchivedPostsScreen(app));
    }
    else if (kind == rowRequests)
    {
        navigator().push(new FollowRequestsScreen(app));
    }
    else if (kind == rowAddAccount)
    {
        navigator().push(new AddAccountScreen(app));
    }
    else if (kind == rowSwitch)
    {
        switchAccount(rowParams[index]);
    }
    else if (kind == rowLogout)
    {
        int id = app.currentId();
        app.actions.logout(id);
        app.session.signOut();
        leaveAccount();
    }
    else if (kind == rowDelete)
    {
        navigator().ask("Delete account", "This removes your account, posts, comments, chats and follows. It cannot be undone.", askDelete, "Delete", "Cancel");
    }
    else if (kind == rowAbout)
    {
        navigator().say("CampusLoop " CAMPUSLOOP_VERSION ", designed and built by Ahmad Basit");
    }
    else if (kind == rowCampus)
    {
        navigator().push(new CampusScreen(app));
    }
    else if (kind == rowGroups)
    {
        navigator().push(new StudyGroupsScreen(app));
    }
    else if (kind == rowInsights)
    {
        navigator().push(new InsightsScreen(app, app.currentId()));
    }
    else if (kind == rowAchievements)
    {
        navigator().push(new AchievementsScreen(app, app.currentId()));
    }
    else if (kind == rowExport)
    {
        try
        {
            std::string name = ExportService::exportProfile(app.users, app.posts, app.rules, app.currentId());
            Platform::offerDownload(FileManager::path(name), name);
            navigator().say("Saved " + name);
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
    }
    else if (kind == rowReports)
    {
        navigator().push(new ReportsScreen(app));
    }
    else if (kind == rowBackup)
    {
        try
        {
            app.actions.saveAllIfChanged();
            int copied = BackupService::backup();
            navigator().say("Backed up " + std::to_string(copied) + " files");
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
    }
    else if (kind == rowRestore)
    {
        if (!BackupService::hasValidBackup())
        {
            navigator().say("There is no valid backup to restore");
        }
        else
        {
            navigator().ask("Restore backup", "Your current data will be replaced by the backup and the app will close.", askRestore, "Restore", "Cancel");
        }
    }
}

void SettingsScreen::updateContent()
{
    int answer = navigator().takeAnswer(askDelete);
    int restoreAnswer = navigator().takeAnswer(askRestore);
    if (restoreAnswer == 1)
    {
        try
        {
            app.undo.finishNow();
            BackupService::restore();
            app.requestRestoreQuit();
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return;
    }
    if (answer == 1)
    {
        int id = app.currentId();
        try
        {
            app.actions.deleteAccount(id, id);
            app.session.forget(id);
            leaveAccount();
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return;
    }

    scroll.setContentHeight(totalHeight());
    scroll.update();
    Rectangle view = scroll.getBounds();
    bool pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    int tapped = -1;

    scroll.beginInput();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < rowKinds.count(); i++)
    {
        int kind = rowKinds[i];
        float height = heightOf(kind);
        Rectangle row = Rectangle{ 0.0f, y, area.width, height };
        if (kind == rowTheme)
        {
            themeToggle.setBounds(Rectangle{ area.width - 16.0f - 52.0f, y + 13.0f, 52.0f, 30.0f });
            themeToggle.update();
            if (themeToggle.wasChanged())
            {
                Theme::get().setDark(themeToggle.isOn());
            }
        }
        else if (kind == rowFullscreen)
        {
            fullToggle.setBounds(Rectangle{ area.width - 16.0f - 52.0f, y + 13.0f, 52.0f, 30.0f });
            fullToggle.update();
            if (fullToggle.wasChanged())
            {
                ToggleFullscreen();
            }
        }
        else if (kind == rowBotDelay)
        {
            botSlider.setBounds(Rectangle{ 24.0f, y + 40.0f, area.width - 48.0f, 24.0f });
            botSlider.update();
            if (botSlider.wasChanged())
            {
                applyBotDelay(static_cast<int>(botSlider.getValue() + 0.5f));
            }
        }
        else if (kind == rowDesktop)
        {
            desktopToggle.setBounds(Rectangle{ area.width - 16.0f - 52.0f, y + 13.0f, 52.0f, 30.0f });
            desktopToggle.update();
            if (desktopToggle.wasChanged())
            {
                DesktopAlertListener::setOn(app.config, desktopToggle.isOn());
            }
        }
        else if (kind == rowCalm)
        {
            calmToggle.setBounds(Rectangle{ area.width - 16.0f - 52.0f, y + 13.0f, 52.0f, 30.0f });
            calmToggle.update();
            if (calmToggle.wasChanged())
            {
                CalmMode::setOn(app.config, calmToggle.isOn());
            }
        }
        else if (kind == rowQuietStart || kind == rowQuietEnd)
        {
            Slider* slider = &quietStartSlider;
            if (kind == rowQuietEnd)
            {
                slider = &quietEndSlider;
            }
            slider->setBounds(Rectangle{ 24.0f, y + 40.0f, area.width - 48.0f, 24.0f });
            slider->update();
            if (slider->wasChanged())
            {
                int start = static_cast<int>(quietStartSlider.getValue() + 0.5f);
                int end = static_cast<int>(quietEndSlider.getValue() + 0.5f);
                CalmMode::setQuietHours(app.config, start, end);
            }
        }
        else if (kind == rowReminder)
        {
            reminderSlider.setBounds(Rectangle{ 24.0f, y + 40.0f, area.width - 48.0f, 24.0f });
            reminderSlider.update();
            if (reminderSlider.wasChanged())
            {
                applyReminder(static_cast<int>(reminderSlider.getValue() + 0.5f) * 5);
            }
        }
        else if (kind != rowHeaderKind && pressed && tapped == -1 && Viewport::over(row))
        {
            tapped = i;
        }
        y = y + height;
    }
    scroll.endInput();

    if (tapped != -1)
    {
        perform(tapped);
    }
}

void SettingsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle view = scroll.getBounds();

    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < rowKinds.count(); i++)
    {
        int kind = rowKinds[i];
        float height = heightOf(kind);
        if (y + height >= view.y && y <= view.y + view.height)
        {
            if (kind == rowHeaderKind)
            {
                Painter::text(textOf(i), 16.0f, y + 16.0f, 13.0f, theme.subtext);
            }
            else
            {
                DrawRectangle(0, static_cast<int>(y), static_cast<int>(area.width), static_cast<int>(height), theme.surface);
                DrawRectangle(0, static_cast<int>(y + height) - 1, static_cast<int>(area.width), 1, theme.border);
                Color ink = theme.text;
                if (kind == rowDelete)
                {
                    ink = theme.danger;
                }
                if (kind == rowBotDelay)
                {
                    std::string text = "Reply delay: " + std::to_string(static_cast<int>(botSlider.getValue() + 0.5f)) + " s";
                    Painter::text(text, 16.0f, y + 12.0f, 17.0f, ink);
                    botSlider.draw();
                }
                else if (kind == rowQuietStart)
                {
                    Painter::text("Quiet hours start: " + hourText(static_cast<int>(quietStartSlider.getValue() + 0.5f)), 16.0f, y + 12.0f, 17.0f, ink);
                    quietStartSlider.draw();
                }
                else if (kind == rowQuietEnd)
                {
                    Painter::text("Quiet hours end: " + hourText(static_cast<int>(quietEndSlider.getValue() + 0.5f)), 16.0f, y + 12.0f, 17.0f, ink);
                    quietEndSlider.draw();
                }
                else if (kind == rowReminder)
                {
                    int minutes = static_cast<int>(reminderSlider.getValue() + 0.5f) * 5;
                    std::string text = "Reminder after: off";
                    if (minutes > 0)
                    {
                        text = "Reminder after: " + std::to_string(minutes) + " min";
                    }
                    Painter::text(text, 16.0f, y + 12.0f, 17.0f, ink);
                    reminderSlider.draw();
                }
                else
                {
                    Painter::text(Painter::fitted(textOf(i), 17.0f, area.width - 100.0f), 16.0f, y + 19.0f, 17.0f, ink);
                    if (kind == rowTheme)
                    {
                        themeToggle.draw();
                    }
                    else if (kind == rowFullscreen)
                    {
                        fullToggle.draw();
                    }
                    else if (kind == rowCalm)
                    {
                        calmToggle.draw();
                    }
                    else if (kind == rowDesktop)
                    {
                        desktopToggle.draw();
                    }
                    else if (kind != rowLogout && kind != rowDelete && kind != rowAbout)
                    {
                        Painter::icon("forward", Rectangle{ area.width - 40.0f, y + 18.0f, 20.0f, 20.0f }, theme.subtext);
                    }
                }
            }
        }
        y = y + height;
    }
    scroll.endClip();
    scroll.draw();
}
