#include "ui/screens/InsightsScreen.h"
#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include <cstdio>

namespace
{
    const float pad = 16.0f;
    const float totalsHeight = 164.0f;
    const float weekHeight = 196.0f;
    const float typeRow = 44.0f;
    const float postRowHeight = 60.0f;
    const float headingHeight = 46.0f;

    std::string oneDecimal(float value)
    {
        char text[32];
        std::snprintf(text, sizeof(text), "%.1f", value);
        return text;
    }

    std::string counted(int count, const std::string& word)
    {
        return std::to_string(count) + " " + word + (count == 1 ? "" : "s");
    }

    void drawCard(Rectangle box)
    {
        Painter::roundOutline(box, 14.0f, Theme::get().border, Theme::get().surface, 1.0f);
    }
}

InsightsScreen::InsightsScreen(AppContext& context, int id)
    : Screen(context, "Insights"), userId(id), service(context.posts, context.users, context.rules)
{
}

void InsightsScreen::onShow()
{
    report = service.reportFor(userId, Time::now());
}

void InsightsScreen::onResize()
{
    scroll.setBounds(area);
}

float InsightsScreen::typesTop() const
{
    return pad + totalsHeight + pad + weekHeight + pad;
}

float InsightsScreen::postsTop() const
{
    return typesTop() + headingHeight + report.types.count() * typeRow + 8.0f + pad;
}

Rectangle InsightsScreen::postRow(int index, float top) const
{
    return Rectangle{ pad, top + headingHeight + index * postRowHeight, area.width - pad * 2.0f, postRowHeight };
}

void InsightsScreen::updateContent()
{
    float total = area.height;
    if (report.posts > 0)
    {
        total = postsTop() + headingHeight + report.top.count() * postRowHeight + 8.0f + pad;
    }
    scroll.setContentHeight(total);
    scroll.update();

    int chosen = 0;
    scroll.beginInput();
    for (int i = 0; i < report.top.count(); i++)
    {
        if (Viewport::over(postRow(i, area.y - scroll.scrollY() + postsTop())))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                chosen = report.top[i].postId;
            }
        }
    }
    scroll.endInput();
    if (chosen != 0)
    {
        navigator().push(new PostDetailScreen(app, chosen));
    }
}

void InsightsScreen::drawTotals(float top) const
{
    Theme& theme = Theme::get();
    const std::string values[4] =
    {
        std::to_string(report.likes), std::to_string(report.comments),
        std::to_string(report.followers), oneDecimal(report.averageEngagement())
    };
    const std::string labels[4] = { "Likes received", "Comments received", "Followers", "Engagement per post" };
    float width = (area.width - pad * 3.0f) / 2.0f;
    float height = (totalsHeight - 12.0f) / 2.0f;
    for (int i = 0; i < 4; i++)
    {
        Rectangle card = Rectangle{ pad + (i % 2) * (width + pad), top + (i / 2) * (height + 12.0f), width, height };
        drawCard(card);
        Painter::text(values[i], card.x + 14.0f, card.y + 12.0f, 26.0f, theme.text);
        Painter::text(Painter::fitted(labels[i], 13.0f, width - 28.0f), card.x + 14.0f, card.y + 48.0f, 13.0f, theme.subtext);
    }
}

void InsightsScreen::drawWeek(float top) const
{
    Theme& theme = Theme::get();
    Rectangle card = Rectangle{ pad, top, area.width - pad * 2.0f, weekHeight };
    drawCard(card);
    Painter::text("Posts in the last 7 days", card.x + 14.0f, card.y + 14.0f, 16.0f, theme.text, true);

    int most = 1;
    for (int i = 0; i < InsightsReport::dayCount; i++)
    {
        if (report.postsPerDay[i] > most)
        {
            most = report.postsPerDay[i];
        }
    }
    const char* dayNames[7] = { "Thu", "Fri", "Sat", "Sun", "Mon", "Tue", "Wed" };
    long long today = Time::now().dayNumber();
    float slot = (card.width - 28.0f) / InsightsReport::dayCount;
    float base = card.y + card.height - 34.0f;
    float room = base - (card.y + 64.0f);
    for (int i = 0; i < InsightsReport::dayCount; i++)
    {
        float left = card.x + 14.0f + i * slot;
        int value = report.postsPerDay[i];
        float height = room * value / most;
        float barWidth = 24.0f;
        Rectangle bar = Rectangle{ left + (slot - barWidth) / 2.0f, base - height, barWidth, height };
        if (value > 0)
        {
            Painter::roundRect(bar, 4.0f, theme.accent);
            Painter::textCentered(std::to_string(value), Rectangle{ left, bar.y - 20.0f, slot, 16.0f }, 13.0f, theme.text);
        }
        std::string name = "Today";
        if (i < InsightsReport::dayCount - 1)
        {
            // Day 0 of the Unix calendar was a Thursday.
            name = dayNames[(today - (InsightsReport::dayCount - 1 - i)) % 7];
        }
        Painter::textCentered(name, Rectangle{ left, base + 9.0f, slot, 16.0f }, 12.0f, theme.subtext);
    }
    DrawRectangleRec(Rectangle{ card.x + 14.0f, base, card.width - 28.0f, 1.0f }, theme.border);
}

void InsightsScreen::drawTypes(float top) const
{
    Theme& theme = Theme::get();
    Rectangle card = Rectangle{ pad, top, area.width - pad * 2.0f, headingHeight + report.types.count() * typeRow + 8.0f };
    drawCard(card);
    Painter::text("Average engagement by post type", card.x + 14.0f, card.y + 14.0f, 16.0f, theme.text, true);

    float most = 0.0f;
    if (!report.types.isEmpty())
    {
        most = report.types[0].average();
    }
    for (int i = 0; i < report.types.count(); i++)
    {
        const TypeInsight& type = report.types[i];
        float y = card.y + headingHeight + i * typeRow;
        float width = card.width - 28.0f;
        std::string value = oneDecimal(type.average());
        Painter::text(type.name, card.x + 14.0f, y, 14.0f, theme.text);
        Painter::text(value, card.x + 14.0f + width - Painter::width(value, 14.0f), y, 14.0f, theme.text);
        Painter::roundRect(Rectangle{ card.x + 14.0f, y + 21.0f, width, 8.0f }, 4.0f, Fade(theme.border, 0.6f));
        if (type.average() > 0.0f)
        {
            float filled = width * type.average() / most;
            if (filled < 8.0f)
            {
                filled = 8.0f;
            }
            Painter::roundRect(Rectangle{ card.x + 14.0f, y + 21.0f, filled, 8.0f }, 4.0f, theme.accent);
        }
    }
}

void InsightsScreen::drawTopPosts(float top) const
{
    Theme& theme = Theme::get();
    Rectangle card = Rectangle{ pad, top, area.width - pad * 2.0f, headingHeight + report.top.count() * postRowHeight + 8.0f };
    drawCard(card);
    Painter::text("Top posts", card.x + 14.0f, card.y + 14.0f, 16.0f, theme.text, true);
    if (!report.bestTag.empty())
    {
        std::string tag = Painter::fitted("Best hashtag: #" + report.bestTag, 13.0f, card.width - 130.0f);
        Painter::text(tag, card.x + card.width - 14.0f - Painter::width(tag, 13.0f), card.y + 16.0f, 13.0f, theme.subtext);
    }
    for (int i = 0; i < report.top.count(); i++)
    {
        const PostInsight& entry = report.top[i];
        Rectangle row = postRow(i, top);
        Painter::text(std::to_string(i + 1), row.x + 14.0f, row.y + 12.0f, 20.0f, theme.accent);
        Painter::text(Painter::fitted(entry.preview, 15.0f, row.width - 84.0f), row.x + 42.0f, row.y + 6.0f, 15.0f, theme.text);
        std::string line = counted(entry.likes, "like") + ", " + counted(entry.comments, "comment");
        Painter::text(line, row.x + 42.0f, row.y + 28.0f, 13.0f, theme.subtext);
        Painter::icon("forward", Rectangle{ row.x + row.width - 32.0f, row.y + 12.0f, 18.0f, 18.0f }, theme.subtext);
    }
}

void InsightsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    if (report.posts == 0)
    {
        Painter::textCentered("No insights yet", Rectangle{ 0.0f, area.y + 100.0f, area.width, 24.0f }, 18.0f, theme.text, true);
        Painter::textCentered("Publish a post and its results appear here", Rectangle{ 0.0f, area.y + 130.0f, area.width, 20.0f }, 14.0f, theme.subtext);
        return;
    }
    scroll.beginClip();
    float top = area.y - scroll.scrollY();
    drawTotals(top + pad);
    drawWeek(top + pad + totalsHeight + pad);
    drawTypes(top + typesTop());
    drawTopPosts(top + postsTop());
    scroll.endClip();
    scroll.draw();
}
