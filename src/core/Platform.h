#pragma once
#include <string>

// The few things that differ between the desktop app and the browser build.
class Platform
{
public:
    static bool isWeb();

    // Moves to the folder that holds resources/, so the app can be started from anywhere.
    static void findResources();

    // Browser only: gives a finished file to the visitor as a download.
    static void offerDownload(const std::string& path, const std::string& name);

    // Browser only: tells the page that the first frame is on screen.
    static void announceReady();

    // Browser only: tells the page that the app has closed.
    static void announceClosed();

    // Browser only: matches the canvas to the page at full pixel density.
    static void fitCanvas();

    // Screen pixels for each layout unit (1.0 on a normal monitor).
    static float pixelRatio();

    // Browser only: how far a finger has dragged since the last call, in layout units.
    static float takeTouchScroll();

    static bool localTime(long long seconds, struct tm& result);
};
