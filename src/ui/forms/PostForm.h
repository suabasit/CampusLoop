#pragma once
#include <string>
#include "ui/AppContext.h"
#include "models/Post.h"
#include "ui/PictureReceiver.h"

class ScreenManager;

class PostForm : public PictureReceiver
{
protected:
    AppContext& app;
    ScreenManager& nav;
    float originY;
    float width;

    PostForm(AppContext& context, ScreenManager& navigator);

    void drawLabel(const std::string& text, float y) const;
    void drawCounter(size_t used, size_t limit, float y) const;

private:
    PostForm(const PostForm& other) = delete;
    PostForm& operator=(const PostForm& other) = delete;

public:
    virtual ~PostForm();

    virtual void place(float y, float newWidth) = 0;
    virtual float getHeight() const = 0;
    virtual void update() = 0;
    virtual void draw() const = 0;
    virtual Post* build() = 0;
    virtual void reset() = 0;
    void onFileChosen(const std::string& path) override;
    virtual bool wantsPicture() const;
};
