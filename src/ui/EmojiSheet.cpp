#include "ui/EmojiSheet.h"
#include <fstream>
#include <sstream>

bool EmojiSheet::indexLoaded = false;
bool EmojiSheet::textureTried = false;
Texture2D EmojiSheet::texture = Texture2D{};
List<int> EmojiSheet::codes;
List<std::string> EmojiSheet::names;

namespace
{
    const char* indexPath = "resources/emoji/emoji_index.txt";
    const char* sheetPath = "resources/emoji/emoji_sheet.png";
}

void EmojiSheet::loadIndex()
{
    if (indexLoaded)
    {
        return;
    }
    indexLoaded = true;
    std::ifstream in(indexPath);
    std::string line;
    while (std::getline(in, line))
    {
        std::istringstream parts(line);
        int cell = -1;
        std::string hex;
        std::string name;
        if (!(parts >> cell >> hex >> name))
        {
            continue;
        }
        if (cell != codes.count())
        {
            continue;
        }
        int code = 0;
        try
        {
            code = std::stoi(hex, nullptr, 16);
        }
        catch (...)
        {
            code = 0;
        }
        codes.add(code);
        names.add(name);
    }
}

bool EmojiSheet::loadTexture()
{
    if (!textureTried)
    {
        textureTried = true;
        texture = LoadTexture(sheetPath);
        if (texture.id != 0)
        {
            SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
        }
    }
    return texture.id != 0;
}

int EmojiSheet::count()
{
    loadIndex();
    return codes.count();
}

int EmojiSheet::findByName(const std::string& name)
{
    loadIndex();
    for (int i = 0; i < names.count(); i++)
    {
        if (names[i] == name)
        {
            return i;
        }
    }
    return -1;
}

int EmojiSheet::findByCode(int codepoint)
{
    loadIndex();
    for (int i = 0; i < codes.count(); i++)
    {
        if (codes[i] == codepoint)
        {
            return i;
        }
    }
    return -1;
}

int EmojiSheet::findAlias(const std::string& word)
{
    if (word == ":)" || word == ":-)")
    {
        return findByName("smile");
    }
    if (word == ":D" || word == ":-D")
    {
        return findByName("grin");
    }
    if (word == ";)" || word == ";-)")
    {
        return findByName("wink");
    }
    if (word == ":(" || word == ":-(")
    {
        return findByName("cry");
    }
    if (word == ":O" || word == ":o")
    {
        return findByName("wow");
    }
    if (word == "<3")
    {
        return findByName("heart");
    }
    if (word == "8)")
    {
        return findByName("cool");
    }
    return -1;
}

std::string EmojiSheet::nameAt(int cell)
{
    loadIndex();
    if (cell < 0 || cell >= names.count())
    {
        return "";
    }
    return names[cell];
}

bool EmojiSheet::draw(int cell, Rectangle box)
{
    if (cell < 0 || cell >= count() || !loadTexture())
    {
        return false;
    }
    Rectangle source = Rectangle{ static_cast<float>((cell % columns) * cellSize), static_cast<float>((cell / columns) * cellSize), static_cast<float>(cellSize), static_cast<float>(cellSize) };
    DrawTexturePro(texture, source, box, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    return true;
}

void EmojiSheet::unload()
{
    if (texture.id != 0)
    {
        UnloadTexture(texture);
    }
    texture = Texture2D{};
    textureTried = false;
}
