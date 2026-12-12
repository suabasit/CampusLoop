#include "app/Application.h"
#include "app/SeedData.h"
#include "services/FileManager.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "ui/widgets/Widget.h"
#include "ui/screens/LoginScreen.h"
#include "ui/screens/ErrorScreen.h"
#include "core/Theme.h"
#include "ui/EmojiSheet.h"
#include "core/Exceptions.h"
#include "core/Platform.h"
#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace
{
    const int reminderRequest = 9001;
    const int digestRequest = 9002;
}

Application::Application()
    : clock(bus),
    bots(chats, users, bus),
    actions(users, posts, chats, notes, relations, images, bus, undo, bots),
    rules(users, relations),
    context(config, users, posts, chats, notes, relations, groups, reports, history, clock, images, bus, undo, actions, rules, session, stories),
    reminders(bus),
    digest(config),
    alerts(users, session, config, desktop),
    remote(users, chats, actions, session),
    startupError(""), dataLoaded(false), showLayout(false), nextSave(0.0), reminderOpen(false), digestOpen(false), announced(false)
{
    bus.subscribe(&notes);
    bus.subscribe(&logger);
    bus.subscribe(&digest);
    bus.subscribe(&alerts);
    bus.subscribe(&remote);
    context.remote = &remote;
    screens.setUndoSource(&undo);
    rules.setGroups(&groups);
    rules.setPosts(&posts);
    actions.attachGroups(&groups);
    actions.attachReports(&reports);
    actions.attachStories(&stories);
}

void Application::loadConfig()
{
    try
    {
        FileManager::ensureDataFolder();
        config.load();
    }
    catch (const AppException& problem)
    {
        std::cerr << "Config: " << problem.what() << std::endl;
    }
    Theme::get().setDark(config.getText("theme", "light") == "dark");
}

void Application::openWindow()
{
    int width = config.getInt("windowWidth", 480);
    int height = config.getInt("windowHeight", 820);
    if (width < 360)
    {
        width = 360;
    }
    if (height < 640)
    {
        height = 640;
    }
    SetTraceLogLevel(LOG_WARNING);
    if (!Platform::isWeb())
    {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    }
    else
    {
        SetConfigFlags(FLAG_MSAA_4X_HINT);
    }
    InitWindow(width, height, "CampusLoop");
    Image icon = LoadImage("resources/icons/campusloop.png");
    if (icon.data != nullptr)
    {
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        SetWindowIcon(icon);
        UnloadImage(icon);
    }
    SetExitKey(KEY_NULL);
    if (!Platform::isWeb())
    {
        // The browser sets its own frame rate and canvas size.
        SetWindowMinSize(360, 640);
        SetTargetFPS(60);
        if (!config.hasKey("windowWidth") && Platform::pixelRatio() > 1.0f)
        {
            SetWindowSize(static_cast<int>(width * Platform::pixelRatio()), static_cast<int>(height * Platform::pixelRatio()));
        }
    }
    Viewport::refresh();
    Painter::init();
}

void Application::loadData()
{
    try
    {
        users.load();
        posts.load();
        chats.load();
        notes.load();
        relations.load();
        groups.load();
        reports.load();
        stories.load();
        Account::setNextId(config.getInt("nextAccountId", 1));
        Post::setNextId(config.getInt("nextPostId", 1));
        Comment::setNextId(config.getInt("nextCommentId", 1));
        Message::setNextId(config.getInt("nextMessageId", 1));
        Chat::setNextId(config.getInt("nextChatId", 1));
        Notification::setNextId(config.getInt("nextNotificationId", 1));
        Group::setNextId(config.getInt("nextGroupId", 1));
        Collection::setNextId(config.getInt("nextCollectionId", 1));
        Story::setNextId(config.getInt("nextStoryId", 1));
        Highlight::setNextId(config.getInt("nextHighlightId", 1));
        dataLoaded = true;
    }
    catch (const AppException& problem)
    {
        startupError = problem.what();
    }
}

void Application::loadReminder()
{
    int seconds = config.getInt("reminderSeconds", 0);
    if (seconds <= 0)
    {
        seconds = config.getInt("reminderMinutes", 0) * 60;
    }
    clock.setLimit(seconds);
}

void Application::checkReminder()
{
    clock.tick();
    if (reminders.takeFlag() && !reminderOpen)
    {
        screens.ask("Take a break?", "You have been using CampusLoop for a while.", reminderRequest, "Keep going", "Take a break");
        reminderOpen = true;
    }
    if (!reminderOpen)
    {
        return;
    }
    int answer = screens.takeAnswer(reminderRequest);
    if (answer == 1)
    {
        reminderOpen = false;
    }
    else if (answer == 2)
    {
        reminderOpen = false;
        context.requestQuit();
    }
}

void Application::checkDigest()
{
    if (digestOpen)
    {
        if (screens.takeAnswer(digestRequest) != 0)
        {
            digestOpen = false;
        }
        return;
    }
    if (reminderOpen || !session.isSignedIn())
    {
        return;
    }
    std::string text;
    if (digest.takeDigest(session.getCurrentId(), text))
    {
        screens.ask("Your digest", text, digestRequest, "OK", "Close");
        digestOpen = true;
    }
}

void Application::handleKeys()
{
    if (IsKeyPressed(KEY_F11) && !Platform::isWeb())
    {
        ToggleFullscreen();
    }
    if (IsKeyPressed(KEY_F1))
    {
        showLayout = !showLayout;
    }
}

void Application::runServices()
{
    try
    {
        undo.tick();
        bots.tick();
        if (dataLoaded)
        {
            actions.releaseDuePosts();
            remote.tick();
        }
    }
    catch (const AppException& problem)
    {
        screens.say(problem.what());
    }
}

void Application::storeSettings()
{
    if (Theme::get().isDark())
    {
        config.setText("theme", "dark");
    }
    else
    {
        config.setText("theme", "light");
    }
    config.setInt("nextAccountId", Account::peekNextId());
    config.setInt("nextPostId", Post::peekNextId());
    config.setInt("nextCommentId", Comment::peekNextId());
    config.setInt("nextMessageId", Message::peekNextId());
    config.setInt("nextChatId", Chat::peekNextId());
    config.setInt("nextNotificationId", Notification::peekNextId());
    config.setInt("nextGroupId", Group::peekNextId());
    config.setInt("nextCollectionId", Collection::peekNextId());
    config.setInt("nextStoryId", Story::peekNextId());
    config.setInt("nextHighlightId", Highlight::peekNextId());
    config.setInt("reminderMinutes", clock.getLimit() / 60);
}

// The id counters have to reach the disk with the data that uses them. If they
// were only written on exit, a crash would hand out the same ids twice.
void Application::saveSettingsIfChanged()
{
    storeSettings();
    std::string current = config.toText();
    if (current != savedSettings)
    {
        config.save();
        savedSettings = current;
    }
}

void Application::autoSave()
{
    if (!dataLoaded)
    {
        return;
    }
    double now = GetTime();
    if (now < nextSave)
    {
        return;
    }
    nextSave = now + 0.5;
    try
    {
        saveSettingsIfChanged();
        actions.autoSave();
    }
    catch (const AppException& problem)
    {
        screens.say(problem.what());
        nextSave = now + 5.0;
    }
}

void Application::drawOverlays() const
{
    Theme& theme = Theme::get();
    const std::string& tip = Widget::currentTooltip();
    if (!tip.empty())
    {
        Vector2 mouse = Viewport::mouse();
        float size = 14.0f;
        float boxWidth = Painter::width(tip, size) + 20.0f;
        float x = mouse.x + 12.0f;
        if (x + boxWidth > Viewport::width())
        {
            x = static_cast<float>(Viewport::width()) - boxWidth - 4.0f;
        }
        float y = mouse.y + 22.0f;
        if (y + 28.0f > Viewport::height())
        {
            y = mouse.y - 36.0f;
        }
        Rectangle box = Rectangle{ x, y, boxWidth, 28.0f };
        Painter::roundRect(box, 6.0f, Color{ 30, 30, 32, 235 });
        Painter::textCentered(tip, box, size, WHITE);
    }

    if (showLayout)
    {
        int width = Viewport::width();
        int height = Viewport::height();
        Color guide = Fade(theme.danger, 0.6f);
        DrawRectangleLines(0, 0, width, height, guide);
        DrawLine(width / 2, 0, width / 2, height, guide);
        DrawLine(0, height / 2, width, height / 2, guide);
        DrawRectangleLines(0, static_cast<int>(Screen::topBarHeight), width, height - static_cast<int>(Screen::topBarHeight) - 56, guide);
        std::string info = std::to_string(GetScreenWidth()) + " x " + std::to_string(GetScreenHeight()) + "  column " + std::to_string(width);
        Painter::text(info, 8.0f, static_cast<float>(height) - 80.0f, 14.0f, theme.danger);
    }
}

void Application::closeDown()
{
    if (dataLoaded && !context.shouldSkipFinalSave())
    {
        try
        {
            actions.saveAllIfChanged();
            storeSettings();
            if (!IsWindowFullscreen() && !Platform::isWeb())
            {
                config.setInt("windowWidth", GetScreenWidth());
                config.setInt("windowHeight", GetScreenHeight());
            }
            config.save();
        }
        catch (const AppException& problem)
        {
            std::cerr << "Save: " << problem.what() << std::endl;
        }
    }
    remote.disconnect();
    desktop.stop();
    screens.clear();
    images.clear();
    EmojiSheet::unload();
    Painter::shutdown();
    CloseWindow();
    Platform::announceClosed();
}

void Application::start()
{
    Platform::findResources();
    loadConfig();
    openWindow();
    desktop.start(GetWindowHandle());
    loadData();
    loadReminder();

    if (dataLoaded)
    {
        SeedData::createIfEmpty(users, posts, images, stories, actions);
        SeedData::createArtIfEmpty(images);
        screens.push(new LoginScreen(context));
    }
    else
    {
        screens.push(new ErrorScreen(context, startupError));
    }
    screens.applyChanges();
}

// Runs one frame. Returns false when the app should close.
bool Application::frame()
{
    if (context.quitRequested())
    {
        return false;
    }
    Platform::fitCanvas();
    Viewport::refresh();
    Widget::beginFrame();
    handleKeys();
    runServices();
    checkReminder();
    checkDigest();
    screens.update();
    Widget::applyCursor();
    autoSave();

    BeginDrawing();
    ClearBackground(Theme::get().border);
    BeginMode2D(Viewport::camera());
    screens.draw();
    drawOverlays();
    EndMode2D();
    EndDrawing();
    if (!announced)
    {
        announced = true;
        Platform::announceReady();
    }
    return true;
}

void Application::run()
{
    start();
#ifdef __EMSCRIPTEN__
    // A browser tab cannot block in a loop, so it calls back for every frame.
    emscripten_set_main_loop_arg([](void* app)
    {
        Application* self = static_cast<Application*>(app);
        if (!self->frame())
        {
            emscripten_cancel_main_loop();
            self->closeDown();
        }
    }, this, 0, true);
#else
    while (!WindowShouldClose() && frame())
    {
    }
    closeDown();
#endif
}
