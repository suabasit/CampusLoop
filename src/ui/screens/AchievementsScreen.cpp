#include "ui/screens/AchievementsScreen.h"
#include "ui/Painter.h"
#include "core/Theme.h"

namespace
{
    const float rowHeight = 64.0f;
}

AchievementsScreen::AchievementsScreen(AppContext& context, int id)
    : Screen(context, "Achievements"), userId(id), service(context.posts, context.users)
{
    stats.postCount = 0;
    stats.streak = 0;
    stats.longestStreak = 0;
    stats.followers = 0;
}

void AchievementsScreen::onShow()
{
    stats = service.statsFor(userId);
}

void AchievementsScreen::updateContent()
{
    stats = service.statsFor(userId);
}

void AchievementsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle card = Rectangle{ 16.0f, area.y + 16.0f, area.width - 32.0f, 96.0f };
    Painter::roundOutline(card, 14.0f, theme.border, theme.surface, 1.0f);

    std::string streak = std::to_string(stats.streak) + " day streak";
    if (stats.streak == 1)
    {
        streak = "1 day streak";
    }
    Painter::text(streak, card.x + 16.0f, card.y + 14.0f, 24.0f, theme.accent);
    Painter::text("Longest: " + std::to_string(stats.longestStreak) + " days", card.x + 16.0f, card.y + 50.0f, 15.0f, theme.text);
    Painter::text(std::to_string(stats.postCount) + " posts - " + std::to_string(stats.followers) + " followers", card.x + 16.0f, card.y + 70.0f, 14.0f, theme.subtext);

    float y = area.y + 132.0f;
    for (int i = 0; i < service.badgeCount(); i++)
    {
        const Badge& badge = service.badgeAt(i);
        bool earned = badge.isEarned(stats);
        Vector2 center = Vector2{ 40.0f, y + rowHeight / 2.0f };
        Color tint = theme.subtext;
        if (earned)
        {
            tint = theme.accent;
        }
        DrawCircleV(center, 22.0f, Fade(tint, 0.15f));
        if (earned)
        {
            Painter::icon("check", Rectangle{ center.x - 11.0f, center.y - 11.0f, 22.0f, 22.0f }, tint);
        }
        else
        {
            Painter::icon("pin", Rectangle{ center.x - 11.0f, center.y - 11.0f, 22.0f, 22.0f }, tint);
        }
        Color ink = theme.text;
        if (!earned)
        {
            ink = theme.subtext;
        }
        Painter::text(badge.name(), 76.0f, y + 12.0f, 17.0f, ink);
        std::string line = badge.description();
        if (!earned)
        {
            line = line + " (locked)";
        }
        Painter::text(Painter::fitted(line, 14.0f, area.width - 92.0f), 76.0f, y + 36.0f, 14.0f, theme.subtext);
        y = y + rowHeight;
    }
}