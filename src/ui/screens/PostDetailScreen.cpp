#include "ui/screens/PostDetailScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/cards/PostCardFactory.h"
#include "ui/widgets/Avatar.h"
#include "ui/Painter.h"
#include "ui/RichText.h"
#include "ui/Viewport.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

namespace
{
    const float rowExtra = 64.0f;
}

PostDetailScreen::PostDetailScreen(AppContext& context, int id)
    : Screen(context, "Post"), postId(id), card(nullptr), sendButton("Post", ButtonFilled),
    replyTarget(0), knownCount(-1), layoutWidth(-1.0f), cardHeight(0.0f), rowsHeight(0.0f),
    dirty(true), scrollToEnd(false)
{
    commentBox.setPlaceholder("Add a comment...");
    commentBox.setMaxLength(300);
}

PostDetailScreen::~PostDetailScreen()
{
    delete card;
}

void PostDetailScreen::onShow()
{
    createCard();
    buildRows();
}

void PostDetailScreen::createCard()
{
    if (card != nullptr)
    {
        return;
    }
    Post* post = app.posts.findById(postId);
    if (post == nullptr)
    {
        return;
    }
    card = PostCardFactory::create(app, navigator(), *post);
    card->setDetail(true);
    dirty = true;
}

float PostDetailScreen::inputHeight() const
{
    if (replyTarget != 0)
    {
        return 82.0f;
    }
    return 56.0f;
}

float PostDetailScreen::indentOf(int depth) const
{
    int shown = depth;
    if (shown > 3)
    {
        shown = 3;
    }
    return shown * 24.0f;
}

float PostDetailScreen::textWidthFor(int depth) const
{
    return area.width - (12.0f + indentOf(depth) + 36.0f) - 12.0f;
}

float PostDetailScreen::firstRowY() const
{
    return scroll.getBounds().y - scroll.scrollY() + cardHeight + 12.0f + 30.0f;
}

Rectangle PostDetailScreen::cancelReplyRect() const
{
    float barTop = area.y + area.height - inputHeight();
    return Rectangle{ area.width - 44.0f, barTop + 2.0f, 36.0f, 26.0f };
}

PostDetailScreen::RowRects PostDetailScreen::actionRects(const Comment& comment, float x, float y) const
{
    RowRects rects;
    float tx = x + 36.0f;
    rects.heart = Rectangle{ tx, y, 50.0f, 24.0f };
    float next = tx + 58.0f;
    float replyWidth = Painter::width("Reply", 13.0f) + 8.0f;
    rects.reply = Rectangle{ next, y, replyWidth, 24.0f };
    next = next + replyWidth + 8.0f;

    rects.hasToggle = comment.replyCount() > 0;
    rects.toggle = Rectangle{ 0.0f, 0.0f, 0.0f, 0.0f };
    rects.toggleText = "";
    if (rects.hasToggle)
    {
        if (collapsed.contains(comment.getId()))
        {
            if (comment.replyCount() == 1)
            {
                rects.toggleText = "View 1 reply";
            }
            else
            {
                rects.toggleText = "View " + std::to_string(comment.replyCount()) + " replies";
            }
        }
        else
        {
            rects.toggleText = "Hide replies";
        }
        float toggleWidth = Painter::width(rects.toggleText, 13.0f) + 8.0f;
        rects.toggle = Rectangle{ next, y, toggleWidth, 24.0f };
        next = next + toggleWidth + 8.0f;
    }

    rects.hasRemove = false;
    rects.remove = Rectangle{ 0.0f, 0.0f, 0.0f, 0.0f };
    Account* me = app.currentUser();
    if (comment.getAuthorId() == app.currentId() || (me != nullptr && me->canDeleteAnyPost()))
    {
        rects.hasRemove = true;
        rects.remove = Rectangle{ next, y, Painter::width("Delete", 13.0f) + 8.0f, 24.0f };
    }
    return rects;
}

void PostDetailScreen::addRows(Comment* comment, int depth, int postAuthorId, int viewerId)
{
    if (!app.rules.canSeeComment(viewerId, comment->getAuthorId(), postAuthorId))
    {
        return;
    }
    rowIds.add(comment->getId());
    rowDepths.add(depth);
    if (collapsed.contains(comment->getId()))
    {
        return;
    }
    for (int i = 0; i < comment->replyCount(); i++)
    {
        addRows(comment->getReply(i), depth + 1, postAuthorId, viewerId);
    }
}

void PostDetailScreen::buildRows()
{
    rowIds.clear();
    rowDepths.clear();
    Post* post = app.posts.findById(postId);
    if (post == nullptr)
    {
        return;
    }
    List<Comment*> roots;
    app.posts.collectComments(postId, roots);
    for (int i = 0; i < roots.count(); i++)
    {
        addRows(roots[i], 0, post->getAuthorId(), app.currentId());
    }
    knownCount = app.posts.commentCountOf(postId);
    dirty = true;
}

void PostDetailScreen::relayout()
{
    layoutWidth = area.width;
    cardHeight = 0.0f;
    if (card != nullptr)
    {
        cardHeight = card->measure(area.width);
    }

    rowHeights.clear();
    rowsHeight = 0.0f;
    for (int i = 0; i < rowIds.count(); i++)
    {
        float height = 0.0f;
        Comment* comment = app.posts.findComment(rowIds[i]);
        if (comment != nullptr)
        {
            height = RichText::height(comment->getText(), textWidthFor(rowDepths[i]), 15.0f, 3.0f) + rowExtra;
        }
        rowHeights.add(height);
        rowsHeight = rowsHeight + height;
    }
    if (rowIds.isEmpty())
    {
        rowsHeight = 50.0f;
    }

    float total = cardHeight + 12.0f + 30.0f + rowsHeight + 24.0f;
    scroll.setContentHeight(total);
    if (scrollToEnd)
    {
        scroll.scrollTo(total);
        scrollToEnd = false;
    }
    dirty = false;
}

void PostDetailScreen::placeControls()
{
    float bar = inputHeight();
    scroll.setBounds(Rectangle{ 0.0f, area.y, area.width, area.height - bar });
    float boxY = area.y + area.height - 48.0f;
    commentBox.setBounds(Rectangle{ 12.0f, boxY, area.width - 12.0f - 12.0f - 72.0f, 40.0f });
    sendButton.setBounds(Rectangle{ area.width - 12.0f - 64.0f, boxY, 64.0f, 40.0f });
}

void PostDetailScreen::sendNow()
{
    try
    {
        if (replyTarget != 0)
        {
            app.actions.addReply(app.currentId(), replyTarget, commentBox.getText());
            replyTarget = 0;
        }
        else
        {
            app.actions.addComment(app.currentId(), postId, commentBox.getText());
            scrollToEnd = true;
        }
        commentBox.clear();
        buildRows();
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

bool PostDetailScreen::pressRow(int index, float y)
{
    Comment* comment = app.posts.findComment(rowIds[index]);
    if (comment == nullptr)
    {
        return false;
    }
    float x = 12.0f + indentOf(rowDepths[index]);
    float textWidth = textWidthFor(rowDepths[index]);
    float textHeight = RichText::height(comment->getText(), textWidth, 15.0f, 3.0f);
    RowRects rects = actionRects(*comment, x, y + 28.0f + textHeight + 4.0f);

    if (Viewport::over(Rectangle{ x, y + 8.0f, 28.0f, 28.0f }))
    {
        Links::openProfile(app, navigator(), comment->getAuthorId());
        return true;
    }
    if (Viewport::over(rects.heart))
    {
        try
        {
            app.actions.toggleCommentLike(app.currentId(), comment->getId());
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return true;
    }
    if (Viewport::over(rects.reply))
    {
        replyTarget = comment->getId();
        commentBox.focus();
        return true;
    }
    if (rects.hasToggle && Viewport::over(rects.toggle))
    {
        int commentId = comment->getId();
        if (collapsed.contains(commentId))
        {
            collapsed.removeItem(commentId);
        }
        else
        {
            collapsed.add(commentId);
        }
        buildRows();
        return true;
    }
    if (rects.hasRemove && Viewport::over(rects.remove))
    {
        try
        {
            app.actions.deleteComment(app.currentId(), comment->getId());
            buildRows();
        }
        catch (const AppException& problem)
        {
            navigator().say(problem.what());
        }
        return true;
    }
    return linkClicked(*comment, x + 36.0f, y + 28.0f, textWidth);
}

void PostDetailScreen::updateContent()
{
    if (app.posts.findById(postId) == nullptr)
    {
        navigator().pop();
        return;
    }
    createCard();
    if (app.posts.commentCountOf(postId) != knownCount)
    {
        buildRows();
    }

    placeControls();
    if (layoutWidth != area.width || dirty)
    {
        relayout();
    }

    scroll.update();
    commentBox.update();
    sendButton.update();
    if (sendButton.wasClicked() || commentBox.wasSubmitted())
    {
        sendNow();
        return;
    }
    if (replyTarget != 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && Viewport::over(cancelReplyRect()))
    {
        replyTarget = 0;
        return;
    }

    Rectangle view = scroll.getBounds();
    scroll.beginInput();
    if (card != nullptr)
    {
        card->setTop(view.y - scroll.scrollY());
        card->update();
        if (card->takeCommentTap())
        {
            commentBox.focus();
        }
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        float y = firstRowY();
        for (int i = 0; i < rowIds.count() && i < rowHeights.count(); i++)
        {
            float height = rowHeights[i];
            if (y + height >= view.y && y <= view.y + view.height)
            {
                if (pressRow(i, y))
                {
                    break;
                }
            }
            y = y + height;
        }
    }
    scroll.endInput();
}

bool PostDetailScreen::linkClicked(const Comment& comment, float x, float y, float width)
{
    Vector2 point = Viewport::mouse();
    if (!Viewport::clipAllows(point))
    {
        return false;
    }
    std::string token;
    if (!RichText::tokenAt(comment.getText(), x, y, width, 15.0f, 3.0f, point, token))
    {
        return false;
    }
    Links::openToken(app, navigator(), token);
    return true;
}

void PostDetailScreen::drawRow(int index, float y) const
{
    Comment* comment = app.posts.findComment(rowIds[index]);
    if (comment == nullptr)
    {
        return;
    }
    Theme& theme = Theme::get();
    float x = 12.0f + indentOf(rowDepths[index]);

    Account* author = app.users.findById(comment->getAuthorId());
    std::string name = "Deleted user";
    std::string file = "";
    if (author != nullptr)
    {
        name = author->getDisplayName();
        file = author->getAvatarName();
    }

    Avatar face(app.images);
    face.setBounds(Rectangle{ x, y + 8.0f, 28.0f, 28.0f });
    face.setSource(file, name);
    face.setMaskColor(theme.background);
    face.draw();

    Painter::text(name, x + 36.0f, y + 8.0f, 14.0f, theme.text);
    Painter::text(comment->getCreatedAt().toLabel(), x + 36.0f + Painter::width(name, 14.0f) + 8.0f, y + 9.0f, 12.0f, theme.subtext);

    float textWidth = textWidthFor(rowDepths[index]);
    float textHeight = RichText::height(comment->getText(), textWidth, 15.0f, 3.0f);
    RichText::draw(comment->getText(), x + 36.0f, y + 28.0f, textWidth, 15.0f, 3.0f, theme.text, theme.accent);

    RowRects rects = actionRects(*comment, x, y + 28.0f + textHeight + 4.0f);
    Rectangle heartIcon = Rectangle{ rects.heart.x, rects.heart.y + 4.0f, 16.0f, 16.0f };
    if (comment->isLikedBy(app.currentId()))
    {
        Painter::icon("heart", heartIcon, theme.like, true);
    }
    else
    {
        Painter::icon("heart", heartIcon, theme.subtext, false);
    }
    if (comment->likeCount() > 0)
    {
        Painter::text(std::to_string(comment->likeCount()), rects.heart.x + 22.0f, rects.heart.y + 5.0f, 13.0f, theme.subtext);
    }
    Painter::text("Reply", rects.reply.x + 4.0f, rects.reply.y + 5.0f, 13.0f, theme.subtext);
    if (rects.hasToggle)
    {
        Painter::text(rects.toggleText, rects.toggle.x + 4.0f, rects.toggle.y + 5.0f, 13.0f, theme.subtext);
    }
    if (rects.hasRemove)
    {
        Painter::text("Delete", rects.remove.x + 4.0f, rects.remove.y + 5.0f, 13.0f, theme.danger);
    }
}

void PostDetailScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle view = scroll.getBounds();

    scroll.beginClip();
    float y = view.y - scroll.scrollY();
    if (card != nullptr)
    {
        card->setTop(y);
        card->draw();
    }
    y = y + cardHeight + 12.0f;
    Painter::text("Comments (" + std::to_string(app.posts.commentCountOf(postId)) + ")", 12.0f, y + 2.0f, 17.0f, theme.text);
    y = y + 30.0f;

    if (rowIds.isEmpty())
    {
        Painter::text("No comments yet. Be the first.", 12.0f, y + 8.0f, 15.0f, theme.subtext);
    }
    for (int i = 0; i < rowIds.count() && i < rowHeights.count(); i++)
    {
        float height = rowHeights[i];
        if (y + height >= view.y && y <= view.y + view.height)
        {
            drawRow(i, y);
        }
        y = y + height;
    }
    scroll.endClip();
    scroll.draw();

    float bar = inputHeight();
    float barTop = area.y + area.height - bar;
    DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), static_cast<int>(bar), theme.surface);
    DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), 1, theme.border);
    if (replyTarget != 0)
    {
        std::string who = "";
        Comment* target = app.posts.findComment(replyTarget);
        if (target != nullptr)
        {
            Account* author = app.users.findById(target->getAuthorId());
            if (author != nullptr)
            {
                who = author->getDisplayName();
            }
        }
        Painter::text("Replying to " + who, 12.0f, barTop + 7.0f, 14.0f, theme.subtext);
        Rectangle cancel = cancelReplyRect();
        Painter::icon("close", Rectangle{ cancel.x + 8.0f, cancel.y + 3.0f, 20.0f, 20.0f }, theme.subtext);
    }
    commentBox.draw();
    sendButton.draw();
}