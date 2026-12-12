#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"

class ChatListScreen : public Screen
{
private:
    ScrollView scroll;
    Button tabButtons[2];
    int tab;
    int requestCount;
    List<int> chatIds;
    int knownChats;
    int knownMessages;

    ChatListScreen(const ChatListScreen& other) = delete;
    ChatListScreen& operator=(const ChatListScreen& other) = delete;

    void rebuild();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit ChatListScreen(AppContext& context);

    void onShow() override;
};