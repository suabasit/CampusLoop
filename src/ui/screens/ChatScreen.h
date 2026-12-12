#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/EmojiPicker.h"
#include "ui/PictureReceiver.h"
#include "ui/bubbles/MessageBubble.h"

class ChatScreen : public Screen, public PictureReceiver
{
private:
    static constexpr float inputBarHeight = 58.0f;

    int chatId;
    ScrollView scroll;
    TextBox inputBox;
    Button sendButton;
    Button photoButton;
    Button emojiButton;
    EmojiPicker picker;
    bool pickerOpen;
    Button heartButton;
    Button checkButton;
    Button unsendButton;
    Button cancelButton;
    int selectedId;
    List<MessageBubble*> bubbles;
    int knownMessages;
    float layoutWidth;
    bool dirty;
    bool scrollToEnd;

    ChatScreen(const ChatScreen& other) = delete;
    ChatScreen& operator=(const ChatScreen& other) = delete;

    Chat* findChat() const;
    int lastOwnIndex() const;
    void clearBubbles();
    void rebuild();
    void relayout();
    void sendNow();
    void handleDrops();
    Message* selectedMessage() const;
    void placeActionBar();
    void updateActionBar();
    void handleBubbleTaps();
    void placePicker();
    void updatePicker();
    void insertEmoji(int cell);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    ChatScreen(AppContext& context, int id);
    ~ChatScreen();

    void onShow() override;
    void onFileChosen(const std::string& path) override;
};