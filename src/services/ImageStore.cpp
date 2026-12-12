#include "services/ImageStore.h"
#include "core/Exceptions.h"
#include "core/Time.h"
#include <filesystem>
#include "core/TextParser.h"

namespace
{
    const int maxSide = 1080;

    std::string fullPath(const std::string& name)
    {
        return "media/" + name;
    }
}

std::string ImageStore::pathOf(const std::string& name)
{
    return fullPath(name);
}

ImageStore::ImageStore()
    : counter(0)
{
}

ImageStore::~ImageStore()
{
    clear();
}

bool ImageStore::folderIsSafe(const std::string& subfolder)
{
    if (subfolder.empty())
    {
        return false;
    }
    if (subfolder.find("..") != std::string::npos)
    {
        return false;
    }
    for (size_t i = 0; i < subfolder.length(); i++)
    {
        char c = subfolder[i];
        if (c == '/' || c == '\\' || c == ':')
        {
            return false;
        }
    }
    return true;
}

bool ImageStore::exists(const std::string& name) const
{
    std::error_code problem;
    bool found = std::filesystem::exists(fullPath(name), problem);
    if (problem)
    {
        return false;
    }
    return found;
}

bool ImageStore::getTexture(const std::string& name, Texture2D& result)
{
    int index = names.indexOf(name);
    if (index != -1)
    {
        result = textures[index];
        return true;
    }
    if (missing.contains(name))
    {
        return false;
    }
    if (!exists(name))
    {
        missing.add(name);
        return false;
    }
    Texture2D loaded = LoadTexture(fullPath(name).c_str());
    if (loaded.id == 0)
    {
        missing.add(name);
        return false;
    }
    names.add(name);
    textures.add(loaded);
    result = loaded;
    return true;
}

// Makes sure the folder is there and returns an unused file name inside it.
std::string ImageStore::newName(const std::string& subfolder)
{
    if (!folderIsSafe(subfolder))
    {
        throw ValidationException("That image folder is not allowed");
    }
    std::error_code problem;
    std::filesystem::create_directories("media/" + subfolder, problem);
    if (problem)
    {
        throw FileException("Could not create the image folder");
    }

    std::string name = "";
    do
    {
        counter++;
        name = subfolder + "/img_" + std::to_string(Time::now().getSeconds()) + "_" + std::to_string(counter) + ".png";
    } while (exists(name));
    return name;
}

std::string ImageStore::savePicture(const Picture& picture, const std::string& subfolder)
{
    if (!picture.isLoaded())
    {
        throw FileException("There is no picture to save");
    }
    std::string name = newName(subfolder);
    if (!picture.save(fullPath(name)))
    {
        throw FileException("Could not save the picture");
    }
    missing.removeItem(name);
    return name;
}

std::string ImageStore::importFile(const std::string& sourcePath, const std::string& subfolder)
{
    Picture picture(sourcePath);
    if (!picture.isLoaded())
    {
        throw FileException("Could not open that picture");
    }
    bool isPng = TextParser::toLower(std::filesystem::path(sourcePath).extension().string()) == ".png";
    if (isPng && picture.width() <= maxSide && picture.height() <= maxSide)
    {
        // Already the right size and format: copying is much faster than encoding again.
        std::string name = newName(subfolder);
        std::error_code problem;
        std::filesystem::copy_file(sourcePath, fullPath(name), problem);
        if (problem)
        {
            throw FileException("Could not save the picture");
        }
        missing.removeItem(name);
        return name;
    }
    picture.resizeMax(maxSide);
    return savePicture(picture, subfolder);
}

void ImageStore::unload(const std::string& name)
{
    int index = names.indexOf(name);
    if (index != -1)
    {
        UnloadTexture(textures[index]);
        names.removeAt(index);
        textures.removeAt(index);
    }
    missing.removeItem(name);
}

void ImageStore::removeFile(const std::string& name)
{
    unload(name);
    std::error_code problem;
    std::filesystem::remove(fullPath(name), problem);
}

void ImageStore::clear()
{
    for (int i = 0; i < textures.count(); i++)
    {
        UnloadTexture(textures[i]);
    }
    names.clear();
    textures.clear();
    missing.clear();
}

void ImageStore::listIn(const std::string& subfolder, List<std::string>& result) const
{
    if (!folderIsSafe(subfolder))
    {
        return;
    }
    std::error_code problem;
    std::filesystem::directory_iterator it("media/" + subfolder, problem);
    if (problem)
    {
        return;
    }
    std::filesystem::directory_iterator end;
    while (it != end)
    {
        std::string ext = TextParser::toLower(it->path().extension().string());
        if (ext == ".png" || ext == ".jpg" || ext == ".jpeg")
        {
            result.add(subfolder + "/" + it->path().filename().string());
        }
        it.increment(problem);
        if (problem)
        {
            break;
        }
    }
}
