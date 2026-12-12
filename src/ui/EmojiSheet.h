#pragma once
#include <string>
#include "raylib.h"
#include "core/List.h"

class EmojiSheet
{
private:
    static bool indexLoaded;
    static bool textureTried;
    static Texture2D texture;
    static List<int> codes;
    static List<std::string> names;

    static void loadIndex();
    static bool loadTexture();

public:
    static const int cellSize = 72;
    static const int columns = 8;

    static int count();
    static int findByName(const std::string& name);
    static int findByCode(int codepoint);
    static int findAlias(const std::string& word);
    static std::string nameAt(int cell);
    static bool draw(int cell, Rectangle box);
    static void unload();
};
