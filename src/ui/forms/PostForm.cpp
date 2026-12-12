#include "ui/forms/PostForm.h"
#include "ui/Painter.h"
#include "core/Theme.h"

PostForm::PostForm(AppContext& context, ScreenManager& navigator)
    : app(context), nav(navigator), originY(0.0f), width(0.0f)
{
}

PostForm::~PostForm()
{
}

void PostForm::onFileChosen(const std::string& path)
{
}

bool PostForm::wantsPicture() const
{
    return false;
}

void PostForm::drawLabel(const std::string& text, float y) const
{
    Painter::text(text, 12.0f, y, 14.0f, Theme::get().subtext);
}

void PostForm::drawCounter(size_t used, size_t limit, float y) const
{
    std::string text = std::to_string(used) + "/" + std::to_string(limit);
    float w = Painter::width(text, 13.0f);
    Painter::text(text, width - 12.0f - w, y, 13.0f, Theme::get().subtext);
}