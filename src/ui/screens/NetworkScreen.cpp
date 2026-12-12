#include "ui/screens/NetworkScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/screens/Links.h"
#include "ui/Painter.h"
#include "services/RemoteChatBridge.h"
#include "services/NetLink.h"
#include "core/Theme.h"
#include "core/Exceptions.h"

NetworkScreen::NetworkScreen(AppContext& context)
    : Screen(context, "Chat with another computer")
{
    portBox.setPlaceholder("Port");
    portBox.setMaxLength(5);
    portBox.setText(std::to_string(NetLink::defaultPort));
    addressBox.setPlaceholder("Other computer's address, e.g. 192.168.1.5");
    addressBox.setMaxLength(60);
    hostButton.setLabel("Host on this computer");
    hostButton.setStyle(ButtonFilled);
    joinButton.setLabel("Join");
    joinButton.setStyle(ButtonFilled);
    chatButton.setLabel("Open chat");
    chatButton.setStyle(ButtonFilled);
    stopButton.setLabel("Disconnect");
    stopButton.setStyle(ButtonOutline);
    stopButton.setTint(Theme::get().danger);
}

void NetworkScreen::onShow()
{
    addresses.clear();
    NetLink::localAddresses(addresses);
}

void NetworkScreen::onResize()
{
    float width = area.width - 32.0f;
    float y = area.y;
    portBox.setBounds(Rectangle{ area.width - 16.0f - 100.0f, y + 150.0f, 100.0f, 40.0f });
    hostButton.setBounds(Rectangle{ 16.0f, y + 230.0f, width, 42.0f });
    addressBox.setBounds(Rectangle{ 16.0f, y + 318.0f, width - 88.0f, 42.0f });
    joinButton.setBounds(Rectangle{ area.width - 16.0f - 80.0f, y + 318.0f, 80.0f, 42.0f });
    float half = (width - 8.0f) / 2.0f;
    chatButton.setBounds(Rectangle{ 16.0f, y + 386.0f, half, 42.0f });
    stopButton.setBounds(Rectangle{ 24.0f + half, y + 386.0f, half, 42.0f });
}

bool NetworkScreen::readPort(int& port)
{
    const std::string& text = portBox.getText();
    if (text.empty() || text.length() > 5)
    {
        navigator().say("Enter a port number between 1024 and 65535");
        return false;
    }
    int value = 0;
    for (size_t i = 0; i < text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            navigator().say("The port can only contain digits");
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (value < 1024 || value > 65535)
    {
        navigator().say("Enter a port number between 1024 and 65535");
        return false;
    }
    port = value;
    return true;
}

void NetworkScreen::hostNow()
{
    int port = 0;
    if (!readPort(port))
    {
        return;
    }
    if (app.remote->host(port))
    {
        navigator().say("Waiting on port " + std::to_string(port) + ". Allow CampusLoop if Windows Firewall asks");
    }
    else
    {
        navigator().say(app.remote->statusText());
    }
}

void NetworkScreen::joinNow()
{
    int port = 0;
    if (!readPort(port))
    {
        return;
    }
    std::string address = addressBox.getText();
    if (address.empty())
    {
        navigator().say("Type the address shown on the other computer");
        return;
    }
    if (!app.remote->join(address, port))
    {
        navigator().say(app.remote->statusText());
    }
}

void NetworkScreen::updateContent()
{
    if (app.remote == nullptr)
    {
        return;
    }
    bool busy = app.remote->isConnected() || app.remote->isWaiting();
    hostButton.setEnabled(!busy);
    joinButton.setEnabled(!busy);
    chatButton.setEnabled(app.remote->getPeerId() != 0);
    stopButton.setEnabled(busy);

    portBox.update();
    addressBox.update();
    hostButton.update();
    joinButton.update();
    chatButton.update();
    stopButton.update();

    if (hostButton.wasClicked())
    {
        hostNow();
    }
    else if (joinButton.wasClicked() || (addressBox.wasSubmitted() && !busy))
    {
        joinNow();
    }
    else if (chatButton.wasClicked())
    {
        Links::openChat(app, navigator(), app.remote->getPeerId());
    }
    else if (stopButton.wasClicked())
    {
        app.remote->disconnect();
    }
}

void NetworkScreen::drawContent() const
{
    Theme& theme = Theme::get();
    if (app.remote == nullptr)
    {
        return;
    }
    float y = area.y;
    Rectangle card = Rectangle{ 16.0f, y + 14.0f, area.width - 32.0f, 60.0f };
    Painter::roundOutline(card, 12.0f, theme.border, theme.surface, 1.0f);
    Color dot = theme.subtext;
    if (app.remote->isConnected())
    {
        dot = Color{ 46, 180, 90, 255 };
    }
    else if (app.remote->isWaiting())
    {
        dot = Color{ 240, 170, 40, 255 };
    }
    DrawCircleV(Vector2{ card.x + 22.0f, card.y + 30.0f }, 7.0f, dot);
    Painter::text(Painter::fitted(app.remote->statusText(), 16.0f, card.width - 52.0f), card.x + 40.0f, card.y + 21.0f, 16.0f, theme.text);

    Painter::text("This computer's address", 16.0f, y + 88.0f, 14.0f, theme.subtext);
    std::string shown = "127.0.0.1 (only for two copies on this computer)";
    if (!addresses.isEmpty())
    {
        shown = addresses[0];
        for (int i = 1; i < addresses.count() && i < 3; i++)
        {
            shown = shown + "   " + addresses[i];
        }
    }
    Painter::text(Painter::fitted(shown, 18.0f, area.width - 32.0f), 16.0f, y + 108.0f, 18.0f, theme.text);

    Painter::text("Port (both computers must use the same one)", 16.0f, y + 161.0f, 14.0f, theme.subtext);
    portBox.draw();

    Painter::text("ON THIS COMPUTER", 16.0f, y + 206.0f, 13.0f, theme.subtext);
    hostButton.draw();
    Painter::text("OR JOIN THE OTHER COMPUTER", 16.0f, y + 294.0f, 13.0f, theme.subtext);
    addressBox.draw();
    joinButton.draw();
    chatButton.draw();
    stopButton.draw();

    float helpTop = y + 450.0f;
    Painter::text("1. On one computer press Host.", 16.0f, helpTop, 14.0f, theme.subtext);
    Painter::text("2. On the other, type its address and press Join.", 16.0f, helpTop + 22.0f, 14.0f, theme.subtext);
    Painter::text("3. Both log in, then press Open chat.", 16.0f, helpTop + 44.0f, 14.0f, theme.subtext);
    Painter::text("Messages go through the normal chat screen.", 16.0f, helpTop + 66.0f, 14.0f, theme.subtext);
}
