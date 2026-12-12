#pragma once
#include <string>
#include "raylib.h"
#include "core/List.h"
#include "services/Picture.h"

class ImageStore
{
private:
    List<std::string> names;
    List<Texture2D> textures;
    List<std::string> missing;
    int counter;

    ImageStore(const ImageStore& other) = delete;
    ImageStore& operator=(const ImageStore& other) = delete;

    static bool folderIsSafe(const std::string& subfolder);
    std::string newName(const std::string& subfolder);

public:
    static std::string pathOf(const std::string& name);

    ImageStore();
    ~ImageStore();

    bool exists(const std::string& name) const;
    bool getTexture(const std::string& name, Texture2D& result);
    std::string importFile(const std::string& sourcePath, const std::string& subfolder);
    std::string savePicture(const Picture& picture, const std::string& subfolder);
    void unload(const std::string& name);
    void removeFile(const std::string& name);
    void clear();
    void listIn(const std::string& subfolder, List<std::string>& result) const;
};
