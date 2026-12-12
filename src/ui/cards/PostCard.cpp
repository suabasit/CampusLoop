#include "ui/cards/PostCard.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/widgets/Avatar.h"
#include "ui/widgets/Widget.h"
#include "ui/Painter.h"
#include "core/TextParser.h"
#include "ui/RichText.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "services/CalmMode.h"
#include <cmath>

namespace
{
    const float pad = 12.0f;
    const float headerHeight = 56.0f;
    const float actionsHeight = 44.0f;
    const float pi = 3.14159265f;
}

PostCard::PostCard(AppContext& context, ScreenManager& navigator, int id)
    : width(0.0f), top(0.0f), bodyH(0.0f), captionHeight(0.0f), linkHeight(0.0f), totalHeight(0.0f),
    popStart(-10.0), revealStart(-10.0), lastPictureClick(-10.0), detail(false), commentTapped(false), boardLink(false),
    app(context), nav(navigator), postId(id)
{
}

PostCard::~PostCard()
{
}

Post* PostCard::findPost() const
{
    return app.posts.findById(postId);
}

bool PostCard::updateBody(Rectangle area, bool pressed)
{
    return false;
}

bool PostCard::showsCaption() const
{
    return true;
}

bool PostCard::likesOnDoubleClick() const
{
    return false;
}

bool PostCard::opensDetailFromBody() const
{
    return true;
}

int PostCard::getPostId() const
{
    return postId;
}

void PostCard::setDetail(bool value)
{
    detail = value;
}

float PostCard::getHeight() const
{
    return totalHeight;
}

void PostCard::setTop(float y)
{
    top = y;
}

bool PostCard::takeCommentTap()
{
    bool result = commentTapped;
    commentTapped = false;
    return result;
}

float PostCard::measure(float newWidth)
{
    width = newWidth;
    Post* post = findPost();
    if (post == nullptr)
    {
        totalHeight = 0.0f;
        return 0.0f;
    }
    bodyH = bodyHeight(width);
    captionHeight = 0.0f;
    if (showsCaption() && !post->getCaption().empty())
    {
        captionHeight = RichText::height(post->getCaption(), width - pad * 2.0f, 16.0f, 4.0f) + 8.0f;
    }
    linkHeight = 0.0f;
    if (!detail && app.posts.commentCountOf(postId) > 0)
    {
        linkHeight = 26.0f;
    }
    totalHeight = headerHeight + bodyH + actionsHeight + captionHeight + linkHeight + 10.0f;
    return totalHeight;
}

Rectangle PostCard::bodyBox() const
{
    return Rectangle{ 0.0f, top + headerHeight, width, bodyH };
}

Rectangle PostCard::authorBox() const
{
    return Rectangle{ 54.0f, top + 4.0f, width - 110.0f, 48.0f };
}

Rectangle PostCard::moreBox() const
{
    return Rectangle{ width - 48.0f, top + 8.0f, 40.0f, 40.0f };
}

Rectangle PostCard::heartBox() const
{
    return Rectangle{ 8.0f, top + headerHeight + bodyH + 4.0f, 36.0f, 36.0f };
}

Rectangle PostCard::commentBox() const
{
    return Rectangle{ 92.0f, top + headerHeight + bodyH + 4.0f, 36.0f, 36.0f };
}

Rectangle PostCard::saveBox() const
{
    return Rectangle{ width - 48.0f, top + headerHeight + bodyH + 4.0f, 36.0f, 36.0f };
}

void PostCard::saveNow()
{
    try
    {
        if (app.actions.toggleSave(app.currentId(), postId))
        {
            nav.say("Saved");
        }
        else
        {
            nav.say("Removed from saved");
        }
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}

Rectangle PostCard::captionBox() const
{
    return Rectangle{ pad, top + headerHeight + bodyH + actionsHeight, width - pad * 2.0f, captionHeight };
}

Rectangle PostCard::linkBox() const
{
    return Rectangle{ 0.0f, top + headerHeight + bodyH + actionsHeight + captionHeight, width, linkHeight };
}

void PostCard::likeNow(bool onlyAdd)
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return;
    }
    if (onlyAdd && post->isLikedBy(app.currentId()))
    {
        popStart = GetTime();
        return;
    }
    try
    {
        bool liked = app.actions.togglePostLike(app.currentId(), postId);
        if (liked)
        {
            popStart = GetTime();
        }
    }
    catch (const AppException& problem)
    {
        nav.say(problem.what());
    }
}

void PostCard::drawPicture(const std::string& name, Rectangle area) const
{
    Texture2D texture = Texture2D{};
    if (app.images.getTexture(name, texture))
    {
        float edge = static_cast<float>(texture.width);
        if (texture.height < texture.width)
        {
            edge = static_cast<float>(texture.height);
        }
        Rectangle source = Rectangle{ (texture.width - edge) / 2.0f, (texture.height - edge) / 2.0f, edge, edge };
        DrawTexturePro(texture, source, area, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        return;
    }
    Theme& theme = Theme::get();
    DrawRectangleRec(area, theme.border);
    Painter::textCentered("Picture not found", area, 16.0f, theme.subtext);
}

bool PostCard::linkClicked(const std::string& text, float x, float y, float maxWidth, float size, float gap)
{
    Vector2 point = Viewport::mouse();
    if (!Viewport::clipAllows(point))
    {
        return false;
    }
    std::string token;
    if (!RichText::tokenAt(text, x, y, maxWidth, size, gap, point, token))
    {
        return false;
    }
    Links::openToken(app, nav, token);
    return true;
}

void PostCard::update()
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return;
    }
    if (post->isCapsule() && app.posts.takeFreshCapsule(postId))
    {
        revealStart = GetTime();
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && Viewport::over(Rectangle{ 0.0f, top, width, totalHeight }))
    {
        nav.openPostMenu(app, postId);
        return;
    }

    bool pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool bodyUsed = updateBody(bodyBox(), pressed);

    bool overAction = false;
    if (Viewport::over(heartBox()) || Viewport::over(commentBox()) || Viewport::over(saveBox()) || Viewport::over(authorBox()))
    {
        overAction = true;
    }
    if (Viewport::over(moreBox()))
    {
        overAction = true;
    }
    if (linkHeight > 0.0f && Viewport::over(linkBox()))
    {
        overAction = true;
    }
    if (overAction)
    {
        Widget::requestCursor(MOUSE_CURSOR_POINTING_HAND);
    }

    if (!pressed || bodyUsed)
    {
        return;
    }

    if (Viewport::over(heartBox()))
    {
        likeNow(false);
        return;
    }
    if (Viewport::over(saveBox()))
    {
        saveNow();
        return;
    }
    if (Viewport::over(commentBox()))
    {
        if (detail)
        {
            commentTapped = true;
        }
        else
        {
            Links::openPost(app, nav, postId);
        }
        return;
    }
    if (Viewport::over(moreBox()))
    {
        nav.openPostMenu(app, postId);
        return;
    }
    if (Viewport::over(authorBox()))
    {
        Links::openProfile(app, nav, post->getAuthorId());
        return;
    }
    if (linkHeight > 0.0f && Viewport::over(linkBox()))
    {
        Links::openPost(app, nav, postId);
        return;
    }
    if (captionHeight > 0.0f)
    {
        Rectangle box = captionBox();
        if (linkClicked(post->getCaption(), box.x, box.y + 2.0f, box.width, 16.0f, 4.0f))
        {
            return;
        }
    }
    if (likesOnDoubleClick() && Viewport::over(bodyBox()))
    {
        double now = GetTime();
        if (now - lastPictureClick < 0.35)
        {
            likeNow(true);
            lastPictureClick = -10.0;
        }
        else
        {
            lastPictureClick = now;
        }
        return;
    }
    if (opensDetailFromBody() && !detail && Viewport::over(bodyBox()))
    {
        Links::openPost(app, nav, postId);
    }
}

void PostCard::draw() const
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();

    DrawRectangle(0, static_cast<int>(top), static_cast<int>(width), static_cast<int>(totalHeight), theme.surface);

    Account* author = app.users.findById(post->getAuthorId());
    std::string name = "Deleted user";
    std::string badge = "";
    std::string avatarFile = "";
    if (author != nullptr)
    {
        name = author->getDisplayName();
        badge = author->getBadge();
        avatarFile = author->getAvatarName();
    }

    Avatar face(app.images);
    face.setBounds(Rectangle{ pad, top + 10.0f, 36.0f, 36.0f });
    face.setSource(avatarFile, name);
    face.setMaskColor(theme.surface);
    face.draw();
    Painter::text(Painter::fitted(name, 16.0f, width - 130.0f, true), 58.0f, top + 10.0f, 16.0f, theme.text, true);
    Color statusInk = theme.subtext;
    if (!post->isLiveAt(Time::now()))
    {
        statusInk = theme.accent;
    }
    Painter::text(Painter::fitted(statusLine(*post, badge), 13.0f, width - 120.0f), 58.0f, top + 30.0f, 13.0f, statusInk);

    Rectangle more = moreBox();
    Painter::icon("dots", Rectangle{ more.x + 8.0f, more.y + 8.0f, 24.0f, 24.0f }, theme.subtext);

    Rectangle body = bodyBox();
    drawBody(body);

    if (likesOnDoubleClick())
    {
        double age = GetTime() - popStart;
        if (age >= 0.0 && age < 0.7)
        {
            float alpha = 1.0f - static_cast<float>(age / 0.7);
            float size = 90.0f + static_cast<float>(age) * 40.0f;
            Rectangle box = Rectangle{ body.x + body.width / 2.0f - size / 2.0f, body.y + body.height / 2.0f - size / 2.0f, size, size };
            Painter::icon("heart", box, Fade(WHITE, alpha), true);
        }
    }

    Rectangle heart = heartBox();
    float grow = 0.0f;
    double age = GetTime() - popStart;
    if (age >= 0.0 && age < 0.3)
    {
        grow = 8.0f * std::sin(static_cast<float>(age / 0.3) * pi);
    }
    Rectangle heartIcon = Rectangle{ heart.x + 6.0f - grow / 2.0f, heart.y + 6.0f - grow / 2.0f, 24.0f + grow, 24.0f + grow };
    if (post->isLikedBy(app.currentId()))
    {
        Painter::icon("heart", heartIcon, theme.like, true);
    }
    else
    {
        Painter::icon("heart", heartIcon, theme.text, false);
    }
    if (post->likeCount() > 0 && !CalmMode::isOn(app.config))
    {
        Painter::text(std::to_string(post->likeCount()), heart.x + 38.0f, heart.y + 10.0f, 16.0f, theme.text);
    }

    Rectangle save = saveBox();
    Rectangle saveIcon = Rectangle{ save.x + 6.0f, save.y + 6.0f, 24.0f, 24.0f };
    if (app.groups.isSaved(app.currentId(), postId))
    {
        Painter::icon("bookmark", saveIcon, theme.accent);
        Painter::fillTriangle(Vector2{ saveIcon.x + 7.0f, saveIcon.y + 3.0f }, Vector2{ saveIcon.x + 17.0f, saveIcon.y + 3.0f }, Vector2{ saveIcon.x + 12.0f, saveIcon.y + 15.0f }, theme.accent);
    }
    else
    {
        Painter::icon("bookmark", saveIcon, theme.text);
    }

    Rectangle comment = commentBox();
    Painter::icon("comment", Rectangle{ comment.x + 6.0f, comment.y + 6.0f, 24.0f, 24.0f }, theme.text);
    int comments = app.posts.commentCountOf(postId);
    if (comments > 0)
    {
        Painter::text(std::to_string(comments), comment.x + 38.0f, comment.y + 10.0f, 16.0f, theme.text);
    }

    if (captionHeight > 0.0f)
    {
        Rectangle box = captionBox();
        RichText::draw(post->getCaption(), box.x, box.y + 2.0f, box.width, 16.0f, 4.0f, theme.text, theme.accent);
    }
    if (linkHeight > 0.0f)
    {
        Rectangle box = linkBox();
        std::string text = "View all " + std::to_string(comments) + " comments";
        if (comments == 1)
        {
            text = "View 1 comment";
        }
        Painter::text(text, pad, box.y + 2.0f, 14.0f, theme.subtext);
    }
    drawReveal();
}

void PostCard::drawTile(Rectangle area) const
{
    Post* post = findPost();
    if (post == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    DrawRectangleRec(area, theme.surface);
    DrawRectangleLinesEx(area, 1.0f, theme.border);
    Painter::text(post->getTypeName(), area.x + 8.0f, area.y + 8.0f, 12.0f, theme.accent);

    List<std::string> lines;
    Painter::wrap(TextParser::withoutMarks(post->getPreview()), area.width - 16.0f, 13.0f, lines);
    float y = area.y + 26.0f;
    for (int i = 0; i < lines.count(); i++)
    {
        if (y + 16.0f > area.y + area.height)
        {
            break;
        }
        Painter::text(Painter::fitted(lines[i], 13.0f, area.width - 16.0f), area.x + 8.0f, y, 13.0f, theme.text);
        y = y + 16.0f;
    }
}

void PostCard::setBoardLink(bool value)
{
    boardLink = value;
}

bool PostCard::opensBoard() const
{
    return boardLink;
}

std::string PostCard::statusLine(const Post& post, const std::string& badge) const
{
    if (post.isDraft())
    {
        return "Draft - only you can see this";
    }
    Time now = Time::now();
    if (!post.isLiveAt(now))
    {
        std::string moment = post.getReleaseTime().toDateString() + " " + post.getReleaseTime().toClockString();
        if (post.isCapsule())
        {
            return "Time capsule - opens " + moment;
        }
        return "Scheduled for " + moment;
    }
    std::string line = badge + " - " + post.getShownAt().toLabel();
    if (post.isCapsule())
    {
        line = line + " - time capsule from " + post.getCreatedAt().toDateString();
    }
    return line;
}

void PostCard::drawReveal() const
{
    double age = GetTime() - revealStart;
    if (age < 0.0 || age > 1.8)
    {
        return;
    }
    Theme& theme = Theme::get();
    float progress = static_cast<float>(age / 1.8);
    float alpha = 1.0f - progress;
    float lift = totalHeight * progress * progress;
    Rectangle cover = Rectangle{ 0.0f, top - lift, width, totalHeight };
    DrawRectangleRec(cover, Fade(theme.accent, 0.92f * alpha));
    float size = 26.0f + 10.0f * progress;
    Rectangle middle = Rectangle{ 0.0f, cover.y + totalHeight / 2.0f - 40.0f, width, size };
    Painter::textCentered("Time capsule opened", middle, size, Fade(WHITE, alpha));
    Rectangle sub = Rectangle{ 0.0f, middle.y + size + 8.0f, width, 18.0f };
    Painter::textCentered("Sealed on " + findPost()->getCreatedAt().toDateString(), sub, 15.0f, Fade(WHITE, alpha));
}
