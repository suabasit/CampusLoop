#include "core/Platform.h"
#include "raylib.h"
#include <ctime>

#ifndef __EMSCRIPTEN__
// GLFW is part of raylib. raylib only reports the display scale when it also
// resizes the window by itself, so the scale is read from GLFW here.
extern "C"
{
    struct GLFWwindow;
    GLFWwindow* glfwGetCurrentContext(void);
    void glfwGetWindowContentScale(GLFWwindow* window, float* xscale, float* yscale);
}
#endif

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

EM_JS(double, pagePixelRatio, (), { return window.devicePixelRatio || 1; });
EM_JS(int, pageWidth, (), { return Math.round(Module.canvas.parentElement.clientWidth * (window.devicePixelRatio || 1)); });
EM_JS(int, pageHeight, (), { return Math.round(Module.canvas.parentElement.clientHeight * (window.devicePixelRatio || 1)); });
EM_JS(void, pageStyleCanvas, (), {
    Module.canvas.style.setProperty('width', '100%', 'important');
    Module.canvas.style.setProperty('height', '100%', 'important');
});
EM_JS(void, pageDownload, (const char* pathText, const char* nameText), {
    const bytes = FS.readFile(UTF8ToString(pathText));
    const link = document.createElement('a');
    link.href = URL.createObjectURL(new Blob([bytes]));
    link.download = UTF8ToString(nameText);
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 1000);
});
EM_JS(void, pageReady, (), { if (Module.onAppReady) Module.onAppReady(); });
EM_JS(double, pageTouchScroll, (), {
    const moved = Module.touchScroll || 0;
    Module.touchScroll = 0;
    return moved;
});
EM_JS(void, pageClosed, (), { if (Module.onAppClosed) Module.onAppClosed(); });
#endif

bool Platform::isWeb()
{
#ifdef __EMSCRIPTEN__
    return true;
#else
    return false;
#endif
}

void Platform::findResources()
{
#ifndef __EMSCRIPTEN__
    if (!DirectoryExists("resources"))
    {
        ChangeDirectory(GetApplicationDirectory());
    }
#endif
}

void Platform::offerDownload(const std::string& path, const std::string& name)
{
#ifdef __EMSCRIPTEN__
    pageDownload(path.c_str(), name.c_str());
#else
    (void)path;
    (void)name;
#endif
}

void Platform::announceReady()
{
#ifdef __EMSCRIPTEN__
    pageReady();
#endif
}

void Platform::announceClosed()
{
#ifdef __EMSCRIPTEN__
    pageClosed();
#endif
}

void Platform::fitCanvas()
{
#ifdef __EMSCRIPTEN__
    int width = pageWidth();
    int height = pageHeight();
    if (width > 0 && height > 0 && (width != GetScreenWidth() || height != GetScreenHeight()))
    {
        SetWindowSize(width, height);
    }
    pageStyleCanvas();
#endif
}

float Platform::pixelRatio()
{
#ifdef __EMSCRIPTEN__
    return static_cast<float>(pagePixelRatio());
#else
    float ratio = 1.0f;
    float vertical = 1.0f;
    GLFWwindow* window = glfwGetCurrentContext();
    if (window != nullptr)
    {
        glfwGetWindowContentScale(window, &ratio, &vertical);
    }
    if (ratio < 1.0f)
    {
        return 1.0f;
    }
    return ratio;
#endif
}

float Platform::takeTouchScroll()
{
#ifdef __EMSCRIPTEN__
    return static_cast<float>(pageTouchScroll());
#else
    return 0.0f;
#endif
}

bool Platform::localTime(long long seconds, struct tm& result)
{
    std::time_t raw = static_cast<std::time_t>(seconds);
#ifdef _WIN32
    return localtime_s(&result, &raw) == 0;
#else
    return localtime_r(&raw, &result) != nullptr;
#endif
}
