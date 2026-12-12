#pragma once
#include <string>

class DesktopNotifier
{
private:
    void* window;
    void* icon;
    bool ownsIcon;
    bool added;

    DesktopNotifier(const DesktopNotifier& other) = delete;
    DesktopNotifier& operator=(const DesktopNotifier& other) = delete;

    void loadIcon();
    void releaseIcon();

public:
    DesktopNotifier();
    ~DesktopNotifier();

    bool start(void* windowHandle);
    void show(const std::string& heading, const std::string& text);
    void stop();
    bool isRunning() const;
    static bool isSupported();
};
