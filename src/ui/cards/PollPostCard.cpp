#include "ui/cards/PollPostCard.h"
#include "ui/screens/ScreenManager.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "ui/RichText.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "models/PollPost.h"

PollPostCard::PollPostCard(AppContext& context, ScreenManager& navigator, int id)
    : PostCard(context, navigator, id)
{
}

bool PollPostCard::showsCaption() const
{
    return false;
}

bool PollPostCard::opensDetailFromBody() const
{
    return false;
}

float PollPostCard::bodyHeight(float width) const
{
    PollPost* poll = static_cast<PollPost*>(findPost());
    if (poll == nullptr)
    {
        return 0.0f;
    }
    float questionHeight = RichText::height(poll->getCaption(), width - 24.0f, 18.0f, 5.0f);
    return 4.0f + questionHeight + 10.0f + poll->optionCount() * 46.0f + 26.0f;
}

void PollPostCard::vote(int optionIndex)
{
    try
    {
        app.actions.votePoll(app.currentId(), postId, optionIndex);
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}

bool PollPostCard::updateBody(Rectangle area, bool pressed)
{
    PollPost* poll = static_cast<PollPost*>(findPost());
    if (poll == nullptr)
    {
        return false;
    }
    if (pressed && linkClicked(poll->getCaption(), 12.0f, area.y + 4.0f, area.width - 24.0f, 18.0f, 5.0f))
    {
        return true;
    }
    float questionHeight = RichText::height(poll->getCaption(), area.width - 24.0f, 18.0f, 5.0f);
    float firstY = area.y + 4.0f + questionHeight + 10.0f;
    for (int i = 0; i < poll->optionCount(); i++)
    {
        Rectangle row = Rectangle{ 12.0f, firstY + i * 46.0f, area.width - 24.0f, 40.0f };
        if (!Viewport::over(row))
        {
            continue;
        }
        if (!poll->hasVoted(app.currentId()))
        {
            Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
        }
        if (pressed)
        {
            vote(i);
            return true;
        }
    }
    return false;
}

void PollPostCard::drawBody(Rectangle area) const
{
    PollPost* poll = static_cast<PollPost*>(findPost());
    if (poll == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    float questionHeight = RichText::height(poll->getCaption(), area.width - 24.0f, 18.0f, 5.0f);
    RichText::draw(poll->getCaption(), 12.0f, area.y + 4.0f, area.width - 24.0f, 18.0f, 5.0f, theme.text, theme.accent);

    float firstY = area.y + 4.0f + questionHeight + 10.0f;
    int total = poll->totalVotes();
    int mine = poll->getChoiceOf(app.currentId());

    for (int i = 0; i < poll->optionCount(); i++)
    {
        Rectangle row = Rectangle{ 12.0f, firstY + i * 46.0f, area.width - 24.0f, 40.0f };
        int votes = poll->votesFor(i);
        float ratio = 0.0f;
        int percent = 0;
        if (total > 0)
        {
            ratio = static_cast<float>(votes) / static_cast<float>(total);
            percent = votes * 100 / total;
        }

        Color edge = theme.border;
        if (mine == i)
        {
            edge = theme.accent;
        }
        Painter::roundOutline(row, 10.0f, edge, theme.surface, 1.5f);
        if (ratio > 0.0f)
        {
            Rectangle fill = Rectangle{ row.x + 1.5f, row.y + 1.5f, (row.width - 3.0f) * ratio, row.height - 3.0f };
            Painter::roundRect(fill, 8.0f, Fade(theme.accent, 0.25f));
        }

        std::string right = std::to_string(votes) + " (" + std::to_string(percent) + "%)";
        float rightWidth = Painter::width(right, 14.0f);
        Painter::text(right, row.x + row.width - rightWidth - 12.0f, row.y + 12.0f, 14.0f, theme.subtext);

        float textX = row.x + 12.0f;
        if (mine == i)
        {
            Painter::icon("check", Rectangle{ textX, row.y + 10.0f, 20.0f, 20.0f }, theme.accent);
            textX = textX + 26.0f;
        }
        std::string label = Painter::fitted(poll->getOption(i), 16.0f, row.width - 36.0f - rightWidth - (textX - row.x));
        Painter::text(label, textX, row.y + 11.0f, 16.0f, theme.text);
    }

    std::string summary = std::to_string(total) + " votes";
    if (total == 1)
    {
        summary = "1 vote";
    }
    Painter::text(summary, 12.0f, firstY + poll->optionCount() * 46.0f + 2.0f, 13.0f, theme.subtext);
}