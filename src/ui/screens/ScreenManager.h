#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/Toast.h"
#include "ui/widgets/Modal.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ContextMenu.h"
#include "services/UndoManager.h"

class ScreenManager
{
private:
    List<Screen*> stack;
    List<int> opCodes;
    List<Screen*> opScreens;
    Toast toast;
    Modal modal;
    UndoManager* undoSource;
    Button undoButton;
    ContextMenu menu;

    ScreenManager(const ScreenManager& other) = delete;
    ScreenManager& operator=(const ScreenManager& other) = delete;

    Rectangle undoRect() const;
    void drawUndoBar() const;

public:
    ScreenManager();
    ~ScreenManager();

    void push(Screen* screen);
    void pop();
    void replaceAll(Screen* screen);
    void applyChanges();

    void update();
    void draw() const;

    int depth() const;
    Screen* top() const;

    void say(const std::string& text);
    void ask(const std::string& heading, const std::string& text, int requestId, const std::string& yesLabel, const std::string& noLabel);
    int takeAnswer(int requestId);
    void setUndoSource(UndoManager* source);
    void openPostMenu(AppContext& app, int postId);
    void clear();
};
