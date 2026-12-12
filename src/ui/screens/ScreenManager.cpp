#include "ui/screens/ScreenManager.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Exceptions.h"
#include "ui/actions/PostActionCatalog.h"

namespace
{
    const int opPush = 1;
    const int opPop = 2;
    const int opReset = 3;
}

ScreenManager::ScreenManager()
    : undoSource(nullptr), undoButton("Undo", ButtonFilled)
{
}

ScreenManager::~ScreenManager()
{
    for (int i = 0; i < stack.count(); i++)
    {
        delete stack[i];
    }
    for (int i = 0; i < opScreens.count(); i++)
    {
        delete opScreens[i];
    }
}

void ScreenManager::push(Screen* screen)
{
    opCodes.add(opPush);
    opScreens.add(screen);
}

void ScreenManager::pop()
{
    opCodes.add(opPop);
    opScreens.add(nullptr);
}

void ScreenManager::replaceAll(Screen* screen)
{
    opCodes.add(opReset);
    opScreens.add(screen);
}

void ScreenManager::applyChanges()
{
    List<int> codes = opCodes;
    List<Screen*> screens = opScreens;
    opCodes.clear();
    opScreens.clear();

    for (int i = 0; i < codes.count(); i++)
    {
        if (codes[i] == opPush)
        {
            screens[i]->attach(this);
            stack.add(screens[i]);
            screens[i]->onShow();
        }
        else if (codes[i] == opPop)
        {
            if (stack.count() > 1)
            {
                delete stack[stack.count() - 1];
                stack.removeAt(stack.count() - 1);
                stack[stack.count() - 1]->onShow();
            }
        }
        else if (codes[i] == opReset)
        {
            for (int j = 0; j < stack.count(); j++)
            {
                delete stack[j];
            }
            stack.clear();
            screens[i]->attach(this);
            stack.add(screens[i]);
            screens[i]->onShow();
        }
    }

    Screen* current = top();
    if (current != nullptr)
    {
        current->resize();
    }
}

Rectangle ScreenManager::undoRect() const
{
    float width = static_cast<float>(Viewport::width());
    float height = static_cast<float>(Viewport::height());
    return Rectangle{ 16.0f, height - 118.0f, width - 32.0f, 44.0f };
}

void ScreenManager::update()
{
    toast.update();
    if (modal.isOpen())
    {
        modal.update();
        applyChanges();
        return;
    }
    if (menu.isOpen())
    {
        menu.update(*this);
        applyChanges();
        return;
    }

    bool barBusy = false;
    if (undoSource != nullptr && undoSource->hasPending())
    {
        Rectangle box = undoRect();
        undoButton.setBounds(Rectangle{ box.x + box.width - 92.0f, box.y + 4.0f, 84.0f, 36.0f });
        undoButton.update();
        if (undoButton.wasClicked())
        {
            try
            {
                undoSource->undo();
                say("Undone");
            }
            catch (const AppException& problem)
            {
                say(problem.what());
            }
        }
        barBusy = Viewport::over(box);
    }

    Screen* current = top();
    if (current != nullptr)
    {
        current->resize();
        if (IsKeyPressed(KEY_ESCAPE) && stack.count() > 1)
        {
            pop();
        }
        else if (!barBusy)
        {
            current->update();
        }
    }
    applyChanges();
}

void ScreenManager::drawUndoBar() const
{
    if (undoSource == nullptr || !undoSource->hasPending())
    {
        return;
    }
    Rectangle box = undoRect();
    Painter::roundRect(box, 12.0f, Color{ 30, 30, 32, 240 });
    std::string text = undoSource->pendingText() + " (" + std::to_string(undoSource->secondsLeft()) + "s)";
    Painter::text(text, box.x + 16.0f, box.y + 14.0f, 16.0f, WHITE);
    undoButton.draw();
}

void ScreenManager::draw() const
{
    Screen* current = top();
    if (current != nullptr)
    {
        current->draw();
    }
    drawUndoBar();
    menu.draw();
    toast.draw();
    modal.draw();
}

int ScreenManager::depth() const
{
    return stack.count();
}

Screen* ScreenManager::top() const
{
    if (stack.isEmpty())
    {
        return nullptr;
    }
    return stack[stack.count() - 1];
}

void ScreenManager::say(const std::string& text)
{
    toast.show(text, 2.5);
}

void ScreenManager::ask(const std::string& heading, const std::string& text, int requestId, const std::string& yesLabel, const std::string& noLabel)
{
    modal.show(heading, text, requestId, yesLabel, noLabel);
}

int ScreenManager::takeAnswer(int requestId)
{
    return modal.takeAnswer(requestId);
}

void ScreenManager::setUndoSource(UndoManager* source)
{
    undoSource = source;
}

void ScreenManager::openPostMenu(AppContext& app, int postId)
{
    Post* post = app.posts.findById(postId);
    if (post == nullptr)
    {
        return;
    }
    List<const PostAction*> allowed;
    PostActionCatalog::collectAllowed(app, *post, allowed);
    menu.show(app, postId, allowed, Viewport::mouse());
}

void ScreenManager::clear()
{
    menu.close();
    for (int i = 0; i < stack.count(); i++)
    {
        delete stack[i];
    }
    stack.clear();
    for (int i = 0; i < opScreens.count(); i++)
    {
        delete opScreens[i];
    }
    opScreens.clear();
    opCodes.clear();
}