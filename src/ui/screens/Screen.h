#pragma once
#include <string>
#include "raylib.h"
#include "ui/AppContext.h"
#include "ui/widgets/Button.h"

class ScreenManager;

class Screen
{
private:
    ScreenManager* nav;
    bool externalArea;
    Button backButton;

    void refreshArea();
    void drawTopBar() const;

protected:
    AppContext& app;
    Rectangle area;
    std::string title;

    virtual void updateContent() = 0;
    virtual void drawContent() const = 0;
    virtual void onResize();

    ScreenManager& navigator() const;

public:
    static constexpr float topBarHeight = 52.0f;

    Screen(AppContext& context, const std::string& screenTitle);
    virtual ~Screen();

    virtual void attach(ScreenManager* manager);
    void setArea(Rectangle newArea);
    void resize();
    void update();
    void draw() const;

    virtual void onShow();
    virtual bool usesTopBar() const;
    const std::string& getTitle() const;
};