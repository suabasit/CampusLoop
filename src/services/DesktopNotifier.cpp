#include "services/DesktopNotifier.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#pragma comment(lib, "shell32.lib")

namespace
{
    const UINT iconId = 1;
    const int appIconId = 101;

    void copyInto(char* target, size_t capacity, const std::string& value)
    {
        size_t length = value.length();
        if (length > capacity - 1)
        {
            length = capacity - 1;
        }
        for (size_t i = 0; i < length; i++)
        {
            target[i] = value[i];
        }
        target[length] = '\0';
    }
}

DesktopNotifier::DesktopNotifier()
    : window(nullptr), icon(nullptr), ownsIcon(false), added(false)
{
}

DesktopNotifier::~DesktopNotifier()
{
    stop();
}

void DesktopNotifier::loadIcon()
{
    int width = GetSystemMetrics(SM_CXSMICON);
    int height = GetSystemMetrics(SM_CYSMICON);
    HANDLE loaded = LoadImageW(nullptr, L"resources\\icons\\campusloop.ico", IMAGE_ICON, width, height, LR_LOADFROMFILE);
    if (loaded != nullptr)
    {
        icon = loaded;
        ownsIcon = true;
        return;
    }
    loaded = LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(appIconId), IMAGE_ICON, width, height, LR_SHARED);
    if (loaded != nullptr)
    {
        icon = loaded;
        ownsIcon = false;
        return;
    }
    icon = LoadIcon(nullptr, IDI_APPLICATION);
    ownsIcon = false;
}

void DesktopNotifier::releaseIcon()
{
    if (icon != nullptr && ownsIcon)
    {
        DestroyIcon(static_cast<HICON>(icon));
    }
    icon = nullptr;
    ownsIcon = false;
}

bool DesktopNotifier::start(void* windowHandle)
{
    if (added || windowHandle == nullptr)
    {
        return added;
    }
    window = windowHandle;
    loadIcon();
    NOTIFYICONDATAA data;
    ZeroMemory(&data, sizeof(data));
    data.cbSize = sizeof(data);
    data.hWnd = static_cast<HWND>(window);
    data.uID = iconId;
    data.uFlags = NIF_ICON | NIF_TIP;
    data.hIcon = static_cast<HICON>(icon);
    copyInto(data.szTip, sizeof(data.szTip), "CampusLoop");
    added = Shell_NotifyIconA(NIM_ADD, &data) == TRUE;
    return added;
}

void DesktopNotifier::show(const std::string& heading, const std::string& text)
{
    if (!added)
    {
        return;
    }
    NOTIFYICONDATAA data;
    ZeroMemory(&data, sizeof(data));
    data.cbSize = sizeof(data);
    data.hWnd = static_cast<HWND>(window);
    data.uID = iconId;
    data.uFlags = NIF_INFO;
    data.dwInfoFlags = NIIF_USER | NIIF_LARGE_ICON;
    data.hBalloonIcon = static_cast<HICON>(icon);
    copyInto(data.szInfoTitle, sizeof(data.szInfoTitle), heading);
    copyInto(data.szInfo, sizeof(data.szInfo), text);
    Shell_NotifyIconA(NIM_MODIFY, &data);
}

void DesktopNotifier::stop()
{
    if (!added)
    {
        return;
    }
    NOTIFYICONDATAA data;
    ZeroMemory(&data, sizeof(data));
    data.cbSize = sizeof(data);
    data.hWnd = static_cast<HWND>(window);
    data.uID = iconId;
    Shell_NotifyIconA(NIM_DELETE, &data);
    added = false;
    releaseIcon();
}

bool DesktopNotifier::isRunning() const
{
    return added;
}

#else

DesktopNotifier::DesktopNotifier()
    : window(nullptr), icon(nullptr), ownsIcon(false), added(false)
{
}

DesktopNotifier::~DesktopNotifier()
{
    stop();
}

bool DesktopNotifier::start(void* windowHandle)
{
    window = windowHandle;
    return false;
}

void DesktopNotifier::show(const std::string& heading, const std::string& text)
{
    if (heading.empty() && text.empty())
    {
        return;
    }
}

void DesktopNotifier::loadIcon()
{
    icon = nullptr;
    ownsIcon = false;
}

void DesktopNotifier::releaseIcon()
{
    icon = nullptr;
    ownsIcon = false;
}

void DesktopNotifier::stop()
{
    added = false;
}

bool DesktopNotifier::isRunning() const
{
    return added;
}

#endif

bool DesktopNotifier::isSupported()
{
#ifdef _WIN32
    return true;
#else
    return false;
#endif
}
