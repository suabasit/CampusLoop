#pragma once
#include "raylib.h"

class Theme
{
private:
    static Theme instance;
    bool dark;

    Theme();
    void applyColors();

public:
    Color background;
    Color surface;
    Color text;
    Color subtext;
    Color accent;
    Color border;
    Color danger;
    Color like;

    static Theme& get();

    bool isDark() const;
    void setDark(bool value);
    void toggle();
};