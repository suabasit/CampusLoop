#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class NetworkScreen : public Screen
{
private:
    TextBox portBox;
    TextBox addressBox;
    Button hostButton;
    Button joinButton;
    Button chatButton;
    Button stopButton;
    List<std::string> addresses;

    NetworkScreen(const NetworkScreen& other) = delete;
    NetworkScreen& operator=(const NetworkScreen& other) = delete;

    bool readPort(int& port);
    void hostNow();
    void joinNow();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit NetworkScreen(AppContext& context);

    void onShow() override;
};
