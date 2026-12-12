#include "ui/screens/StoryScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/StoryViewersScreen.h"
#include "ui/screens/HighlightEditScreen.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const Color backdrop = Color{ 12, 12, 14, 255 };
    const float headerSpace = 70.0f;
    const float footerSpace = 64.0f;
}

StoryScreen::StoryScreen(AppContext& context, const List<int>& authorIds, int firstIndex)
    : Screen(context, "Story"), authors(authorIds), startIndex(firstIndex), authorIndex(-1),
    storyIndex(0), elapsed(0.0f), started(false), finished(false), pressing(false), holdTime(0.0f),
    highlightId(0), editing(false)
{
    sendButton.setIcon("send");
    sendButton.setStyle(ButtonPlain);
    sendButton.setTint(WHITE);
    sendButton.setTooltip("Send reply");
    viewersButton.setStyle(ButtonOutline);
    viewersButton.setTint(WHITE);
    closeButton.setIcon("close");
    closeButton.setStyle(ButtonPlain);
    closeButton.setTint(WHITE);
    closeButton.setTooltip("Close");
    replyBox.setMaxLength(500);
    editButton.setLabel("Edit highlight");
    editButton.setStyle(ButtonOutline);
    editButton.setTint(WHITE);
}

StoryScreen::StoryScreen(AppContext& context, int highlight)
    : StoryScreen(context, List<int>(), 0)
{
    highlightId = highlight;
}

bool StoryScreen::inHighlight() const
{
    return highlightId != 0;
}

bool StoryScreen::openHighlight()
{
    Highlight* highlight = app.stories.findHighlight(highlightId);
    if (highlight == nullptr)
    {
        return false;
    }
    int me = app.currentId();
    List<int> ids;
    for (int i = 0; i < highlight->storyCount(); i++)
    {
        Story* story = app.stories.findById(highlight->storyIdAt(i));
        if (story != nullptr && app.rules.canSeeStory(me, *story))
        {
            ids.add(story->getId());
        }
    }
    if (ids.isEmpty())
    {
        return false;
    }
    authors.clear();
    authors.add(highlight->getOwnerId());
    authorIndex = 0;
    storyIds = ids;
    showStory(0);
    return true;
}

bool StoryScreen::usesTopBar() const
{
    return false;
}

void StoryScreen::onShow()
{
    if (started)
    {
        if (editing)
        {
            finish();
        }
        return;
    }
    started = true;
    if (inHighlight())
    {
        if (!openHighlight())
        {
            navigator().say("This highlight is empty");
            finish();
        }
        return;
    }
    int index = startIndex;
    while (index < authors.count())
    {
        if (openAuthor(index, true))
        {
            return;
        }
        index++;
    }
    finish();
}

void StoryScreen::onResize()
{
    float bottom = bottomTop();
    closeButton.setBounds(Rectangle{ area.width - 50.0f, area.y + 20.0f, 40.0f, 40.0f });
    replyBox.setBounds(Rectangle{ 12.0f, bottom + 12.0f, area.width - 76.0f, 40.0f });
    sendButton.setBounds(Rectangle{ area.width - 56.0f, bottom + 10.0f, 44.0f, 44.0f });
    viewersButton.setBounds(Rectangle{ 12.0f, bottom + 12.0f, 170.0f, 40.0f });
    editButton.setBounds(Rectangle{ 12.0f, bottom + 12.0f, 170.0f, 40.0f });
}

float StoryScreen::bottomTop() const
{
    return area.y + area.height - footerSpace;
}

Rectangle StoryScreen::pictureRect() const
{
    return Rectangle{ 0.0f, area.y + headerSpace, area.width, area.height - headerSpace - footerSpace };
}

std::string StoryScreen::timeLeftText(const Story& story) const
{
    long long left = story.getExpiry() - Time::now();
    if (left < 0)
    {
        left = 0;
    }
    if (left >= 3600)
    {
        return "Disappears in " + std::to_string(left / 3600) + " h";
    }
    return "Disappears in " + std::to_string(left / 60 + 1) + " min";
}

Story* StoryScreen::current() const
{
    if (storyIndex < 0 || storyIndex >= storyIds.count())
    {
        return nullptr;
    }
    return app.stories.findById(storyIds[storyIndex]);
}

bool StoryScreen::isOwn() const
{
    Story* story = current();
    if (story == nullptr)
    {
        return false;
    }
    return story->getAuthorId() == app.currentId();
}

bool StoryScreen::openAuthor(int index, bool fromStart)
{
    if (index < 0 || index >= authors.count())
    {
        return false;
    }
    int me = app.currentId();
    List<Story*> active;
    app.stories.collectActiveBy(authors[index], Time::now(), active);
    List<int> ids;
    for (int i = 0; i < active.count(); i++)
    {
        if (app.rules.canSeeStory(me, *active[i]))
        {
            ids.add(active[i]->getId());
        }
    }
    if (ids.isEmpty())
    {
        return false;
    }
    authorIndex = index;
    storyIds = ids;

    int first = 0;
    if (!fromStart)
    {
        first = ids.count() - 1;
    }
    else
    {
        for (int i = 0; i < active.count(); i++)
        {
            if (!active[i]->isSeenBy(me))
            {
                first = ids.indexOf(active[i]->getId());
                break;
            }
        }
        if (first < 0)
        {
            first = 0;
        }
    }

    Account* author = app.users.findById(authors[index]);
    if (author != nullptr)
    {
        replyBox.setPlaceholder("Reply to " + author->getDisplayName() + "...");
    }
    replyBox.clear();
    showStory(first);
    return true;
}

void StoryScreen::showStory(int index)
{
    storyIndex = index;
    elapsed = 0.0f;
    Story* story = current();
    if (story == nullptr || inHighlight())
    {
        return;
    }
    try
    {
        app.actions.viewStory(app.currentId(), story->getId());
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void StoryScreen::goNext()
{
    if (storyIndex + 1 < storyIds.count())
    {
        showStory(storyIndex + 1);
        return;
    }
    if (inHighlight())
    {
        finish();
        return;
    }
    int index = authorIndex + 1;
    while (index < authors.count())
    {
        if (openAuthor(index, true))
        {
            return;
        }
        index++;
    }
    finish();
}

void StoryScreen::goBack()
{
    if (storyIndex > 0)
    {
        showStory(storyIndex - 1);
        return;
    }
    if (inHighlight())
    {
        elapsed = 0.0f;
        return;
    }
    int index = authorIndex - 1;
    while (index >= 0)
    {
        if (openAuthor(index, false))
        {
            return;
        }
        index--;
    }
    elapsed = 0.0f;
}

void StoryScreen::finish()
{
    if (finished)
    {
        return;
    }
    finished = true;
    TextBox::clearFocus();
    navigator().pop();
}

void StoryScreen::sendReply()
{
    Story* story = current();
    if (story == nullptr)
    {
        return;
    }
    try
    {
        app.actions.replyToStory(app.currentId(), story->getId(), replyBox.getText());
        replyBox.clear();
        TextBox::clearFocus();
        navigator().say("Reply sent");
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void StoryScreen::updateContent()
{
    if (finished || !started)
    {
        return;
    }
    Story* story = current();
    if (story == nullptr || (!inHighlight() && !story->isActive()))
    {
        goNext();
        return;
    }

    closeButton.update();
    if (closeButton.wasClicked())
    {
        finish();
        return;
    }

    bool paused = false;
    if (inHighlight())
    {
        if (isOwn())
        {
            editButton.update();
            if (editButton.wasClicked())
            {
                editing = true;
                navigator().push(new HighlightEditScreen(app, highlightId));
                return;
            }
        }
    }
    else if (isOwn())
    {
        viewersButton.setLabel("Seen by " + std::to_string(story->viewerCount()));
        viewersButton.update();
        if (viewersButton.wasClicked())
        {
            navigator().push(new StoryViewersScreen(app, story->getId()));
            return;
        }
    }
    else
    {
        replyBox.update();
        sendButton.update();
        if (sendButton.wasClicked() || replyBox.wasSubmitted())
        {
            sendReply();
        }
        paused = replyBox.isFocused();
    }

    Rectangle picture = pictureRect();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && Viewport::over(picture))
    {
        pressing = true;
        holdTime = 0.0f;
        TextBox::clearFocus();
    }
    if (pressing)
    {
        paused = true;
        holdTime = holdTime + GetFrameTime();
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            pressing = false;
            if (holdTime < 0.3f)
            {
                if (Viewport::mouse().x < picture.width / 3.0f)
                {
                    goBack();
                }
                else
                {
                    goNext();
                }
                return;
            }
        }
    }

    if (!paused)
    {
        elapsed = elapsed + GetFrameTime();
    }
    if (elapsed >= storySeconds)
    {
        goNext();
    }
}

void StoryScreen::drawContent() const
{
    DrawRectangleRec(area, backdrop);
    Story* story = current();
    if (story == nullptr)
    {
        return;
    }

    int total = storyIds.count();
    float gap = 4.0f;
    float segment = (area.width - 24.0f - gap * (total - 1)) / total;
    for (int i = 0; i < total; i++)
    {
        float x = 12.0f + i * (segment + gap);
        Rectangle bar = Rectangle{ x, area.y + 10.0f, segment, 3.0f };
        DrawRectangleRec(bar, Fade(WHITE, 0.35f));
        float filled = 0.0f;
        if (i < storyIndex)
        {
            filled = 1.0f;
        }
        else if (i == storyIndex)
        {
            filled = elapsed / storySeconds;
            if (filled > 1.0f)
            {
                filled = 1.0f;
            }
        }
        DrawRectangleRec(Rectangle{ x, bar.y, segment * filled, 3.0f }, WHITE);
    }

    Account* author = app.users.findById(story->getAuthorId());
    std::string name = "Deleted user";
    Avatar face(app.images);
    face.setBounds(Rectangle{ 12.0f, area.y + 22.0f, 38.0f, 38.0f });
    if (author != nullptr)
    {
        name = author->getDisplayName();
        face.setSource(author->getAvatarName(), name);
    }
    else
    {
        face.setSource("", name);
    }
    face.setMaskColor(backdrop);
    face.draw();
    Painter::text(Painter::fitted(name, 16.0f, area.width - 140.0f), 60.0f, area.y + 24.0f, 16.0f, WHITE);
    std::string detail = story->getCreatedAt().toLabel();
    if (inHighlight())
    {
        Highlight* highlight = app.stories.findHighlight(highlightId);
        if (highlight != nullptr)
        {
            detail = highlight->getName() + " - " + story->getCreatedAt().toDateString();
        }
    }
    Painter::text(Painter::fitted(detail, 12.0f, area.width - 140.0f), 60.0f, area.y + 44.0f, 12.0f, Fade(WHITE, 0.7f));
    closeButton.draw();

    Rectangle frame = pictureRect();
    Texture2D texture = Texture2D{};
    if (app.images.getTexture(story->getImageName(), texture) && texture.width > 0 && texture.height > 0)
    {
        float scale = frame.width / texture.width;
        if (texture.height * scale > frame.height)
        {
            scale = frame.height / texture.height;
        }
        float shownWidth = texture.width * scale;
        float shownHeight = texture.height * scale;
        Rectangle target = Rectangle{ frame.x + (frame.width - shownWidth) / 2.0f, frame.y + (frame.height - shownHeight) / 2.0f, shownWidth, shownHeight };
        Rectangle source = Rectangle{ 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
        DrawTexturePro(texture, source, target, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    }
    else
    {
        Painter::textCentered("Picture not found", frame, 16.0f, Fade(WHITE, 0.7f));
    }

    if (!story->getCaption().empty())
    {
        Rectangle band = Rectangle{ 0.0f, frame.y + frame.height - 52.0f, area.width, 52.0f };
        DrawRectangleRec(band, Fade(BLACK, 0.55f));
        Painter::textCentered(Painter::fitted(story->getCaption(), 16.0f, area.width - 32.0f), band, 16.0f, WHITE);
    }

    if (inHighlight())
    {
        if (isOwn())
        {
            editButton.draw();
        }
    }
    else if (isOwn())
    {
        viewersButton.draw();
        Painter::text(timeLeftText(*story), 196.0f, bottomTop() + 24.0f, 12.0f, Fade(WHITE, 0.6f));
    }
    else
    {
        replyBox.draw();
        sendButton.draw();
    }
}
