#include "ui/screens/ReportPostScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "models/Report.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

ReportPostScreen::ReportPostScreen(AppContext& context, int id, int screensToClose)
    : Screen(context, "Report post"), postId(id), closeCount(screensToClose)
{
}

Rectangle ReportPostScreen::rowRect(int index) const
{
    return Rectangle{ 16.0f, area.y + 64.0f + index * 58.0f, area.width - 32.0f, 50.0f };
}

void ReportPostScreen::updateContent()
{
    for (int i = 0; i < Report::reasonCount(); i++)
    {
        if (!Viewport::over(rowRect(i)))
        {
            continue;
        }
        Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            continue;
        }
        try
        {
            app.actions.reportPost(app.currentId(), postId, Report::reasonAt(i));
            navigator().say("Report sent to the admins");
            for (int step = 0; step < closeCount; step++)
            {
                navigator().pop();
            }
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return;
    }
}

void ReportPostScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Painter::text("Why are you reporting this post?", 16.0f, area.y + 24.0f, 17.0f, theme.text);
    for (int i = 0; i < Report::reasonCount(); i++)
    {
        Rectangle row = rowRect(i);
        Color edge = theme.border;
        if (Viewport::over(row))
        {
            edge = theme.accent;
        }
        Painter::roundOutline(row, 10.0f, edge, theme.surface, 1.5f);
        Painter::text(Report::reasonAt(i), row.x + 16.0f, row.y + 16.0f, 17.0f, theme.text);
        Painter::icon("forward", Rectangle{ row.x + row.width - 34.0f, row.y + 15.0f, 20.0f, 20.0f }, theme.subtext);
    }
}