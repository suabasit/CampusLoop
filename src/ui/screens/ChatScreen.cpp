#include "ui/screens/ChatScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/ImagePickerScreen.h"
#include "ui/bubbles/MessageBubbleFactory.h"
#include "ui/Painter.h"
#include "ui/Viewport.h"
#include "services/Picture.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"
#include "ui/EmojiSheet.h"

namespace
{
    std::string titleFor(AppContext& context, int chatId)
    {
        Chat* chat = context.chats.findById(chatId);
        if (chat == nullptr)
        {
            return "Chat";
        }
        Account* other = context.users.findById(chat->otherUser(context.currentId()));
        if (other == nullptr)
        {
            return "Deleted user";
        }
        return other->getDisplayName();
    }
}

ChatScreen::ChatScreen(AppContext& context, int id)
    : Screen(context, titleFor(context, id)), chatId(id), sendButton("Send", ButtonFilled),
    pickerOpen(false), heartButton("Love", ButtonOutline), checkButton("Agree", ButtonOutline), unsendButton("Unsend", ButtonOutline),
    cancelButton("Cancel", ButtonPlain), selectedId(0),
    knownMessages(-1), layoutWidth(-1.0f), dirty(true), scrollToEnd(false)
{
    heartButton.setIcon("heart");
    checkButton.setIcon("check");
    inputBox.setPlaceholder("Message...");
    inputBox.setMaxLength(500);
    photoButton.setIcon("plus");
    photoButton.setStyle(ButtonPlain);
    photoButton.setTooltip("Send a picture");
    emojiButton.setStyle(ButtonPlain);
    emojiButton.setTooltip("Emoji");
}

ChatScreen::~ChatScreen()
{
    clearBubbles();
}

Chat* ChatScreen::findChat() const
{
    return app.chats.findById(chatId);
}

int ChatScreen::lastOwnIndex() const
{
    Chat* chat = findChat();
    if (chat == nullptr)
    {
        return -1;
    }
    for (int i = chat->messageCount() - 1; i >= 0; i--)
    {
        if (chat->getMessage(i)->getSenderId() == app.currentId())
        {
            return i;
        }
    }
    return -1;
}

void ChatScreen::clearBubbles()
{
    for (int i = 0; i < bubbles.count(); i++)
    {
        delete bubbles[i];
    }
    bubbles.clear();
}

void ChatScreen::onShow()
{
    rebuild();
    scrollToEnd = true;
    inputBox.focus();
}

void ChatScreen::onResize()
{
    float barTop = area.y + area.height - inputBarHeight;
    scroll.setBounds(Rectangle{ 0.0f, area.y, area.width, area.height - inputBarHeight });
    photoButton.setBounds(Rectangle{ 6.0f, barTop + 7.0f, 44.0f, 44.0f });
    emojiButton.setBounds(Rectangle{ 50.0f, barTop + 7.0f, 44.0f, 44.0f });
    inputBox.setBounds(Rectangle{ 100.0f, barTop + 9.0f, area.width - 184.0f, 40.0f });
    placePicker();
    sendButton.setBounds(Rectangle{ area.width - 76.0f, barTop + 9.0f, 64.0f, 40.0f });
}

void ChatScreen::placePicker()
{
    float barTop = area.y + area.height - inputBarHeight;
    float width = area.width - 16.0f;
    if (width > 420.0f)
    {
        width = 420.0f;
    }
    float height = EmojiPicker::heightFor(width);
    picker.setBounds(Rectangle{ 8.0f, barTop - height - 6.0f, width, height });
}

void ChatScreen::insertEmoji(int cell)
{
    std::string name = EmojiSheet::nameAt(cell);
    if (name.empty())
    {
        return;
    }
    std::string text = inputBox.getText();
    if (!text.empty() && text[text.length() - 1] != ' ')
    {
        text += " ";
    }
    text += ":" + name + ": ";
    if (text.length() > 500)
    {
        navigator().say("The message is too long for another emoji");
        return;
    }
    inputBox.setText(text);
    inputBox.focus();
}

void ChatScreen::updatePicker()
{
    picker.update();
    int cell = picker.takePicked();
    if (cell != -1)
    {
        insertEmoji(cell);
    }
    emojiButton.update();
    if (emojiButton.wasClicked())
    {
        pickerOpen = false;
        return;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && cell == -1 && !Viewport::over(picker.getBounds()))
    {
        pickerOpen = false;
    }
    inputBox.update();
    sendButton.update();
    if (sendButton.wasClicked() || inputBox.wasSubmitted())
    {
        sendNow();
        pickerOpen = false;
    }
}

void ChatScreen::rebuild()
{
    clearBubbles();
    Chat* chat = findChat();
    if (chat == nullptr)
    {
        return;
    }
    for (int i = 0; i < chat->messageCount(); i++)
    {
        bubbles.add(MessageBubbleFactory::create(app, *chat->getMessage(i)));
    }
    knownMessages = chat->messageCount();
    dirty = true;
}

void ChatScreen::relayout()
{
    layoutWidth = area.width;
    float total = 12.0f;
    for (int i = 0; i < bubbles.count(); i++)
    {
        total = total + bubbles[i]->measure(area.width);
    }
    total = total + 12.0f;
    scroll.setContentHeight(total);
    if (scrollToEnd)
    {
        scroll.scrollTo(total);
        scrollToEnd = false;
    }
    dirty = false;
}

void ChatScreen::sendNow()
{
    if (TextParser::isBlank(inputBox.getText()))
    {
        return;
    }
    try
    {
        app.actions.sendText(app.currentId(), chatId, inputBox.getText());
        inputBox.clear();
        scrollToEnd = true;
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void ChatScreen::onFileChosen(const std::string& path)
{
    Picture picture(path);
    if (!picture.isLoaded())
    {
        navigator().say("Could not open that picture");
        return;
    }
    picture.resizeMax(1080);
    std::string name = "";
    try
    {
        name = app.images.savePicture(picture, "chats");
        app.actions.sendPhoto(app.currentId(), chatId, name);
        scrollToEnd = true;
    }
    catch (const AppException& problem)
    {
        if (!name.empty())
        {
            app.images.removeFile(name);
        }
        navigator().say(problem.what());
    }
}

void ChatScreen::handleDrops()
{
    if (!IsFileDropped())
    {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (files.count > 0)
    {
        onFileChosen(files.paths[0]);
    }
    UnloadDroppedFiles(files);
}

Message* ChatScreen::selectedMessage() const
{
    if (selectedId == 0)
    {
        return nullptr;
    }
    Chat* chat = findChat();
    if (chat == nullptr)
    {
        return nullptr;
    }
    return chat->findMessage(selectedId);
}

void ChatScreen::placeActionBar()
{
    float barTop = area.y + area.height - inputBarHeight;
    float y = barTop + 10.0f;
    Message* message = selectedMessage();
    bool mine = message != nullptr && message->getSenderId() == app.currentId();
    int slots = 3;
    if (mine)
    {
        slots = 4;
    }
    float each = (area.width - 24.0f - (slots - 1) * 6.0f) / slots;
    heartButton.setBounds(Rectangle{ 12.0f, y, each, 38.0f });
    checkButton.setBounds(Rectangle{ 12.0f + (each + 6.0f), y, each, 38.0f });
    unsendButton.setVisible(mine);
    if (mine)
    {
        unsendButton.setBounds(Rectangle{ 12.0f + (each + 6.0f) * 2.0f, y, each, 38.0f });
        cancelButton.setBounds(Rectangle{ 12.0f + (each + 6.0f) * 3.0f, y, each, 38.0f });
    }
    else
    {
        cancelButton.setBounds(Rectangle{ 12.0f + (each + 6.0f) * 2.0f, y, each, 38.0f });
    }
    unsendButton.setTint(Theme::get().danger);
}

void ChatScreen::updateActionBar()
{
    placeActionBar();
    heartButton.update();
    checkButton.update();
    unsendButton.update();
    cancelButton.update();
    try
    {
        if (heartButton.wasClicked())
        {
            app.actions.reactToMessage(app.currentId(), chatId, selectedId, ReactionHeart);
            selectedId = 0;
        }
        else if (checkButton.wasClicked())
        {
            app.actions.reactToMessage(app.currentId(), chatId, selectedId, ReactionCheck);
            selectedId = 0;
        }
        else if (unsendButton.wasClicked())
        {
            app.actions.unsendMessage(app.currentId(), chatId, selectedId);
            selectedId = 0;
        }
        else if (cancelButton.wasClicked())
        {
            selectedId = 0;
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
        selectedId = 0;
    }
}

void ChatScreen::handleBubbleTaps()
{
    bool left = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool right = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    if (!left && !right)
    {
        return;
    }
    Rectangle view = scroll.getBounds();
    scroll.beginInput();
    float y = view.y - scroll.scrollY() + 12.0f;
    for (int i = 0; i < bubbles.count(); i++)
    {
        float height = bubbles[i]->getHeight();
        if (Viewport::over(bubbles[i]->bodyRect(y)))
        {
            if (right)
            {
                selectedId = bubbles[i]->getMessageId();
            }
            else if (selectedId == 0)
            {
                bubbles[i]->onPress(navigator());
            }
            break;
        }
        y = y + height;
    }
    scroll.endInput();
}

void ChatScreen::updateContent()
{
    Chat* chat = findChat();
    if (chat == nullptr)
    {
        navigator().pop();
        return;
    }
    app.actions.markChatSeen(app.currentId(), chatId);

    if (chat->messageCount() != knownMessages)
    {
        bool follow = scroll.isNearBottom(120.0f);
        rebuild();
        if (follow)
        {
            scrollToEnd = true;
        }
    }
    if (layoutWidth != area.width || dirty)
    {
        relayout();
    }

    if (pickerOpen)
    {
        updatePicker();
        return;
    }
    scroll.update();
    if (selectedId != 0 && selectedMessage() == nullptr)
    {
        selectedId = 0;
    }
    handleBubbleTaps();
    if (selectedId != 0)
    {
        updateActionBar();
        return;
    }
    inputBox.update();
    sendButton.update();
    photoButton.update();
    emojiButton.update();
    handleDrops();

    if (emojiButton.wasClicked())
    {
        pickerOpen = true;
        return;
    }

    if (photoButton.wasClicked())
    {
        navigator().push(new ImagePickerScreen(app, this));
        return;
    }
    if (sendButton.wasClicked() || inputBox.wasSubmitted())
    {
        sendNow();
    }
}

void ChatScreen::drawContent() const
{
    Theme& theme = Theme::get();
    Rectangle view = scroll.getBounds();
    int ownIndex = lastOwnIndex();

    scroll.beginClip();
    float y = view.y - scroll.scrollY() + 12.0f;
    for (int i = 0; i < bubbles.count(); i++)
    {
        float height = bubbles[i]->getHeight();
        if (y + height >= view.y && y <= view.y + view.height)
        {
            bubbles[i]->draw(y, i == ownIndex, bubbles[i]->getMessageId() == selectedId);
        }
        y = y + height;
    }
    scroll.endClip();
    scroll.draw();

    if (bubbles.isEmpty())
    {
        Painter::textCentered("No messages yet", Rectangle{ 0.0f, view.y + 80.0f, area.width, 24.0f }, 18.0f, theme.text);
        Painter::textCentered("Say hello", Rectangle{ 0.0f, view.y + 110.0f, area.width, 20.0f }, 14.0f, theme.subtext);
    }

    float barTop = area.y + area.height - inputBarHeight;
    DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), static_cast<int>(inputBarHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(barTop), static_cast<int>(area.width), 1, theme.border);
    if (selectedId != 0)
    {
        heartButton.draw();
        checkButton.draw();
        unsendButton.draw();
        cancelButton.draw();
        return;
    }
    photoButton.draw();
    emojiButton.draw();
    Rectangle face = emojiButton.getBounds();
    EmojiSheet::draw(EmojiSheet::findByName("smile"), Rectangle{ face.x + 10.0f, face.y + 10.0f, 24.0f, 24.0f });
    inputBox.draw();
    sendButton.draw();
    if (pickerOpen)
    {
        picker.draw();
    }
}