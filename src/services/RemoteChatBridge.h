#pragma once
#include <string>
#include "core/EventListener.h"
#include "core/Session.h"
#include "services/NetLink.h"
#include "services/UserManager.h"
#include "services/ChatManager.h"
#include "services/InteractionService.h"

class RemoteChatBridge : public EventListener
{
private:
    NetLink link;
    UserManager& users;
    ChatManager& chats;
    InteractionService& actions;
    const Session& session;
    int peerId;
    int localId;
    int announcedId;
    bool delivering;
    std::string remoteName;
    std::string note;

    RemoteChatBridge(const RemoteChatBridge& other) = delete;
    RemoteChatBridge& operator=(const RemoteChatBridge& other) = delete;

    static std::string escape(const std::string& text);
    static std::string unescape(const std::string& text);
    static void splitFields(const std::string& line, List<std::string>& fields);

    void announce();
    void handleLine(const std::string& line);
    void meetPeer(const std::string& username, const std::string& displayName);
    void linkLocal();
    void receiveText(const std::string& text);

public:
    RemoteChatBridge(UserManager& userManager, ChatManager& chatManager, InteractionService& interaction, const Session& activeSession);

    bool host(int port);
    bool join(const std::string& address, int port);
    void disconnect();
    void tick();

    bool isConnected() const;
    bool isWaiting() const;
    int getPeerId() const;
    std::string statusText() const;

    void onEvent(const Event& event) override;
};
