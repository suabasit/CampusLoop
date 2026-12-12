#pragma once
#include <string>
#include "raylib.h"

class Widget
{
private:
    static std::string pendingTooltip;
    static MouseCursor pendingCursor;

protected:
    Rectangle bounds;
    bool visible;
    bool enabled;
    bool hovered;
    bool pressed;
    bool clicked;
    std::string tooltip;

    virtual MouseCursor cursorKind() const;

public:
    Widget();
    explicit Widget(Rectangle area);
    virtual ~Widget();

    void setBounds(Rectangle area);
    Rectangle getBounds() const;
    void setVisible(bool value);
    bool isVisible() const;
    void setEnabled(bool value);
    bool isEnabled() const;
    void setTooltip(const std::string& text);

    bool isHovered() const;
    bool isPressed() const;
    bool wasClicked() const;

    virtual bool hitTest(Vector2 point) const;
    virtual void update();
    virtual void draw() const = 0;

    static void beginFrame();
    static void applyCursor();
    static void requestCursor(MouseCursor cursor);
    static const std::string& currentTooltip();
};