#include "ui/screens/ReportsScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "core/TextParser.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Time.h"
#include "core/Exceptions.h"

namespace
{
    const float rowHeight = 138.0f;
}

ReportsScreen::ReportsScreen(AppContext& context)
    : Screen(context, "Reports queue"), knownReports(-1), knownPosts(-1)
{
}

void ReportsScreen::onShow()
{
    rebuild();
}

void ReportsScreen::onResize()
{
    scroll.setBounds(area);
}

Rectangle ReportsScreen::buttonRect(float y, int index) const
{
    float each = (area.width - 24.0f - 16.0f) / 3.0f;
    return Rectangle{ 12.0f + index * (each + 8.0f), y + rowHeight - 50.0f, each, 36.0f };
}

void ReportsScreen::rebuild()
{
    postIds.clear();
    reporterIds.clear();
    reasons.clear();
    times.clear();
    for (int i = 0; i < app.reports.count(); i++)
    {
        const Report& report = app.reports.at(i);
        if (app.posts.findById(report.getPostId()) == nullptr)
        {
            continue;
        }
        postIds.add(report.getPostId());
        reporterIds.add(report.getReporterId());
        reasons.add(report.getReason());
        times.add(report.getCreatedAt().getSeconds());
    }
    knownReports = app.reports.count();
    knownPosts = app.posts.count();
}

void ReportsScreen::handleTaps()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }
    int me = app.currentId();
    Rectangle view = scroll.getBounds();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < postIds.count(); i++)
    {
        try
        {
            if (Viewport::over(buttonRect(y, 0)))
            {
                Links::openPost(app, navigator(), postIds[i]);
                return;
            }
            if (Viewport::over(buttonRect(y, 1)))
            {
                app.actions.dismissReport(me, postIds[i], reporterIds[i]);
                navigator().say("Report dismissed");
                rebuild();
                return;
            }
            if (Viewport::over(buttonRect(y, 2)))
            {
                app.actions.deletePost(me, postIds[i]);
                rebuild();
                return;
            }
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
            rebuild();
            return;
        }
        y = y + rowHeight;
    }
}

void ReportsScreen::updateContent()
{
    Account* me = app.currentUser();
    if (me == nullptr || !me->canViewReports())
    {
        navigator().pop();
        return;
    }
    if (app.reports.count() != knownReports || app.posts.count() != knownPosts)
    {
        rebuild();
    }
    scroll.setContentHeight(postIds.count() * rowHeight + 16.0f);
    scroll.update();
    scroll.beginInput();
    handleTaps();
    scroll.endInput();
}

void ReportsScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle view = scroll.getBounds();

    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 8.0f;
    for (int i = 0; i < postIds.count(); i++)
    {
        Post* post = app.posts.findById(postIds[i]);
        if (post != nullptr && y + rowHeight >= view.y && y <= view.y + view.height)
        {
            DrawRectangle(0, static_cast<int>(y), static_cast<int>(area.width), static_cast<int>(rowHeight), theme.surface);
            DrawRectangle(0, static_cast<int>(y + rowHeight) - 1, static_cast<int>(area.width), 1, theme.border);

            Account* reporter = app.users.findById(reporterIds[i]);
            Account* author = app.users.findById(post->getAuthorId());
            std::string reporterName = "Deleted user";
            if (reporter != nullptr)
            {
                reporterName = reporter->getDisplayName();
            }
            std::string authorName = "Deleted user";
            if (author != nullptr)
            {
                authorName = author->getDisplayName();
            }

            Painter::text(Painter::fitted(reasons[i], 17.0f, area.width - 120.0f), 12.0f, y + 10.0f, 17.0f, theme.danger);
            std::string when = Time(times[i]).toLabel();
            float whenWidth = Painter::width(when, 12.0f);
            Painter::text(when, area.width - 12.0f - whenWidth, y + 13.0f, 12.0f, theme.subtext);
            Painter::text(Painter::fitted("Reported by " + reporterName + " - " + std::to_string(app.reports.countForPost(postIds[i])) + " report(s) on this post", 13.0f, area.width - 24.0f), 12.0f, y + 34.0f, 13.0f, theme.subtext);
            Painter::text(Painter::fitted(post->getTypeName() + " by " + authorName + ": " + TextParser::withoutMarks(post->getPreview()), 14.0f, area.width - 24.0f), 12.0f, y + 58.0f, 14.0f, theme.text);

            const char* labels[3] = { "Open", "Dismiss", "Delete post" };
            for (int b = 0; b < 3; b++)
            {
                Rectangle box = buttonRect(y, b);
                if (b == 2)
                {
                    Painter::roundRect(box, 8.0f, theme.danger);
                    Painter::textCentered(labels[b], box, 14.0f, WHITE);
                }
                else
                {
                    Painter::roundOutline(box, 8.0f, theme.border, theme.surface, 1.5f);
                    Painter::textCentered(labels[b], box, 14.0f, theme.text);
                }
            }
        }
        y = y + rowHeight;
    }
    scroll.endClip();
    scroll.draw();

    if (postIds.isEmpty())
    {
        Painter::textCentered("No reports to review", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Reported posts appear here", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }
}
