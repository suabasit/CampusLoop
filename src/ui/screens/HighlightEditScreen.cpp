#include "ui/screens/HighlightEditScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float formHeight = 116.0f;
    const int askDelete = 1;

    std::string titleFor(int highlight)
    {
        if (highlight == 0)
        {
            return "New highlight";
        }
        return "Edit highlight";
    }
}

HighlightEditScreen::HighlightEditScreen(AppContext& context, int highlight)
    : Screen(context, titleFor(highlight)), highlightId(highlight)
{
    nameBox.setPlaceholder("Highlight name");
    nameBox.setMaxLength(20);
    saveButton.setStyle(ButtonFilled);
    if (highlight == 0)
    {
        saveButton.setLabel("Create");
    }
    else
    {
        saveButton.setLabel("Save");
    }
    deleteButton.setLabel("Delete");
    deleteButton.setStyle(ButtonOutline);
    deleteButton.setTint(Theme::get().danger);
}

void HighlightEditScreen::onShow()
{
    storyIds.clear();
    List<Story*> mine;
    app.stories.collectAllBy(app.currentId(), mine);
    for (int i = 0; i < mine.count(); i++)
    {
        storyIds.add(mine[i]->getId());
    }
    if (highlightId == 0)
    {
        return;
    }
    Highlight* highlight = app.stories.findHighlight(highlightId);
    if (highlight == nullptr)
    {
        return;
    }
    nameBox.setText(highlight->getName());
    chosen.clear();
    for (int i = 0; i < highlight->storyCount(); i++)
    {
        chosen.add(highlight->storyIdAt(i));
    }
}

void HighlightEditScreen::onResize()
{
    float buttonWidth = 96.0f;
    if (highlightId == 0)
    {
        nameBox.setBounds(Rectangle{ 16.0f, area.y + 14.0f, area.width - 32.0f - buttonWidth - 8.0f, 40.0f });
        saveButton.setBounds(Rectangle{ area.width - 16.0f - buttonWidth, area.y + 14.0f, buttonWidth, 40.0f });
    }
    else
    {
        nameBox.setBounds(Rectangle{ 16.0f, area.y + 14.0f, area.width - 32.0f - buttonWidth * 2.0f - 16.0f, 40.0f });
        saveButton.setBounds(Rectangle{ area.width - 16.0f - buttonWidth * 2.0f - 8.0f, area.y + 14.0f, buttonWidth, 40.0f });
        deleteButton.setBounds(Rectangle{ area.width - 16.0f - buttonWidth, area.y + 14.0f, buttonWidth, 40.0f });
    }
    scroll.setBounds(Rectangle{ 0.0f, area.y + formHeight, area.width, area.height - formHeight });
}

float HighlightEditScreen::tileWidth() const
{
    return (area.width - 2.0f) / 3.0f;
}

float HighlightEditScreen::tileHeight() const
{
    return tileWidth() * 4.0f / 3.0f;
}

Rectangle HighlightEditScreen::tileRect(int index, float top) const
{
    float x = (index % 3) * (tileWidth() + 1.0f);
    float y = top + (index / 3) * (tileHeight() + 1.0f);
    return Rectangle{ x, y, tileWidth(), tileHeight() };
}

void HighlightEditScreen::toggle(int storyId)
{
    if (chosen.contains(storyId))
    {
        chosen.removeItem(storyId);
    }
    else
    {
        chosen.add(storyId);
    }
}

void HighlightEditScreen::saveNow()
{
    try
    {
        if (highlightId == 0)
        {
            app.actions.createHighlight(app.currentId(), nameBox.getText(), chosen);
            navigator().say("Highlight added to your profile");
        }
        else
        {
            app.actions.updateHighlight(app.currentId(), highlightId, nameBox.getText(), chosen);
            navigator().say("Highlight saved");
        }
        TextBox::clearFocus();
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void HighlightEditScreen::deleteNow()
{
    try
    {
        app.actions.deleteHighlight(app.currentId(), highlightId);
        navigator().say("Highlight deleted");
        navigator().pop();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void HighlightEditScreen::updateContent()
{
    if (navigator().takeAnswer(askDelete) == 1)
    {
        deleteNow();
        return;
    }
    nameBox.update();
    saveButton.update();
    if (saveButton.wasClicked() || nameBox.wasSubmitted())
    {
        saveNow();
        return;
    }
    if (highlightId != 0)
    {
        deleteButton.update();
        if (deleteButton.wasClicked())
        {
            navigator().ask("Delete highlight", "The stories stay saved. Only this circle is removed.", askDelete, "Delete", "Cancel");
            return;
        }
    }

    int rows = (storyIds.count() + 2) / 3;
    scroll.setContentHeight(rows * (tileHeight() + 1.0f) + 16.0f);
    scroll.update();
    scroll.beginInput();
    float top = scroll.getBounds().y - scroll.scrollY();
    int picked = 0;
    for (int i = 0; i < storyIds.count(); i++)
    {
        if (Viewport::over(tileRect(i, top)))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                picked = storyIds[i];
            }
        }
    }
    scroll.endInput();
    if (picked != 0)
    {
        toggle(picked);
    }
}

void HighlightEditScreen::drawContent() const
{
    Theme& theme = Theme::get();
    nameBox.draw();
    saveButton.draw();
    if (highlightId != 0)
    {
        deleteButton.draw();
    }
    std::string hint = "Tap stories to pick them - " + std::to_string(chosen.count()) + " picked";
    Painter::text(hint, 16.0f, area.y + 70.0f, 14.0f, theme.subtext);
    Painter::text("Old stories stay here after they leave the story row", 16.0f, area.y + 90.0f, 12.0f, theme.subtext);

    if (storyIds.isEmpty())
    {
        Painter::textCentered("You have no stories yet", Rectangle{ 0.0f, area.y + formHeight + 40.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Add one from the story row on Home", Rectangle{ 0.0f, area.y + formHeight + 68.0f, area.width, 20.0f }, 14.0f, theme.subtext);
        return;
    }

    scroll.beginClip();
    float top = scroll.getBounds().y - scroll.scrollY();
    for (int i = 0; i < storyIds.count(); i++)
    {
        Rectangle tile = tileRect(i, top);
        Story* story = app.stories.findById(storyIds[i]);
        if (story == nullptr)
        {
            continue;
        }
        Texture2D texture = Texture2D{};
        if (app.images.getTexture(story->getImageName(), texture) && texture.width > 0 && texture.height > 0)
        {
            float wanted = tile.width / tile.height;
            float sourceWidth = static_cast<float>(texture.width);
            float sourceHeight = sourceWidth / wanted;
            if (sourceHeight > texture.height)
            {
                sourceHeight = static_cast<float>(texture.height);
                sourceWidth = sourceHeight * wanted;
            }
            Rectangle source = Rectangle{ (texture.width - sourceWidth) / 2.0f, (texture.height - sourceHeight) / 2.0f, sourceWidth, sourceHeight };
            DrawTexturePro(texture, source, tile, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawRectangleRec(tile, theme.border);
        }
        Rectangle band = Rectangle{ tile.x, tile.y + tile.height - 24.0f, tile.width, 24.0f };
        DrawRectangleRec(band, Fade(BLACK, 0.45f));
        Painter::text(story->getCreatedAt().toDateString(), band.x + 6.0f, band.y + 5.0f, 12.0f, WHITE);

        int order = chosen.indexOf(storyIds[i]);
        Vector2 badge = Vector2{ tile.x + tile.width - 18.0f, tile.y + 18.0f };
        if (order != -1)
        {
            DrawRectangleLinesEx(tile, 3.0f, theme.accent);
            DrawCircleV(badge, 12.0f, theme.accent);
            Painter::textCentered(std::to_string(order + 1), Rectangle{ badge.x - 12.0f, badge.y - 12.0f, 24.0f, 24.0f }, 13.0f, WHITE);
        }
        else
        {
            DrawCircleV(badge, 12.0f, Fade(BLACK, 0.35f));
            DrawRing(badge, 10.5f, 12.0f, 0.0f, 360.0f, 32, WHITE);
        }
    }
    scroll.endClip();
    scroll.draw();
}
