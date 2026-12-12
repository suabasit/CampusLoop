#include "services/RemoteChatBridge.h"
#include "models/PeerAccount.h"
#include "core/Exceptions.h"
#include "core/Time.h"

namespace
{
    const size_t longestText = 500;
}

RemoteChatBridge::RemoteChatBridge(UserManager& userManager, ChatManager& chatManager, InteractionService& interaction, const Session& activeSession)
    : users(userManager), chats(chatManager), actions(interaction), session(activeSession),
    peerId(0), localId(0), announcedId(0), delivering(false), remoteName(""), note("")
{
}

std::string RemoteChatBridge::escape(const std::string& text)
{
    std::string result = "";
    for (size_t i = 0; i < text.length(); i++)
    {
        char c = text[i];
        if (c == '\\')
        {
            result += "\\\\";
        }
        else if (c == '\t')
        {
            result += "\\t";
        }
        else if (c == '\n')
        {
            result += "\\n";
        }
        else if (c != '\r')
        {
            result += c;
        }
    }
    return result;
}

std::string RemoteChatBridge::unescape(const std::string& text)
{
    std::string result = "";
    for (size_t i = 0; i < text.length(); i++)
    {
        char c = text[i];
        if (c != '\\' || i + 1 >= text.length())
        {
            result += c;
            continue;
        }
        char next = text[i + 1];
        i++;
        if (next == 't')
        {
            result += '\t';
        }
        else if (next == 'n')
        {
            result += '\n';
        }
        else
        {
            result += next;
        }
    }
    return result;
}

void RemoteChatBridge::splitFields(const std::string& line, List<std::string>& fields)
{
    std::string current = "";
    for (size_t i = 0; i < line.length(); i++)
    {
        if (line[i] == '\t')
        {
            fields.add(unescape(current));
            current = "";
        }
        else
        {
            current += line[i];
        }
    }
    fields.add(unescape(current));
}

bool RemoteChatBridge::host(int port)
{
    note = "";
    announcedId = 0;
    return link.listen(port);
}

bool RemoteChatBridge::join(const std::string& address, int port)
{
    note = "";
    announcedId = 0;
    return link.connectTo(address, port);
}

void RemoteChatBridge::disconnect()
{
    if (link.isConnected())
    {
        link.send("BYE");
    }
    link.close();
    announcedId = 0;
    note = "Disconnected";
}

void RemoteChatBridge::announce()
{
    if (!session.isSignedIn())
    {
        return;
    }
    int current = session.getCurrentId();
    if (current == announcedId)
    {
        return;
    }
    Account* me = users.findById(current);
    if (me == nullptr || dynamic_cast<PeerAccount*>(me) != nullptr)
    {
        return;
    }
    if (link.send("HELLO\t" + escape(me->getUsername()) + "\t" + escape(me->getDisplayName())))
    {
        announcedId = current;
        localId = current;
        linkLocal();
    }
}

void RemoteChatBridge::meetPeer(const std::string& username, const std::string& displayName)
{
    if (username.empty())
    {
        return;
    }
    std::string localName = "net." + username;
    if (localName.length() > 20)
    {
        localName = localName.substr(0, 20);
    }
    std::string shownName = displayName;
    if (shownName.empty())
    {
        shownName = username;
    }

    Account* existing = users.findByUsername(localName);
    PeerAccount* peerAccount = dynamic_cast<PeerAccount*>(existing);
    if (existing != nullptr && peerAccount == nullptr)
    {
        note = "A local account already uses the name " + localName;
        return;
    }
    if (peerAccount == nullptr)
    {
        std::string secret = "peer-" + std::to_string(Time::now().getSeconds()) + "-" + username;
        peerAccount = new PeerAccount(localName, shownName, secret, username);
        users.addAccount(peerAccount);
    }
    else if (peerAccount->getDisplayName() != shownName)
    {
        peerAccount->setDisplayName(shownName);
        users.markChanged();
    }
    peerId = peerAccount->getId();
    remoteName = shownName;
    linkLocal();
}

void RemoteChatBridge::linkLocal()
{
    if (localId == 0 || peerId == 0)
    {
        return;
    }
    if (!users.isFollowing(localId, peerId))
    {
        try
        {
            users.follow(localId, peerId);
        }
        catch (const AppException& problem)
        {
            note = problem.what();
        }
    }
    chats.openChat(localId, peerId);
}

void RemoteChatBridge::receiveText(const std::string& text)
{
    if (peerId == 0 || localId == 0 || text.empty())
    {
        return;
    }
    std::string clipped = text;
    if (clipped.length() > longestText)
    {
        clipped = clipped.substr(0, longestText);
    }
    delivering = true;
    try
    {
        Chat* chat = actions.openChat(peerId, localId);
        actions.sendText(peerId, chat->getId(), clipped);
    }
    catch (const AppException& problem)
    {
        note = problem.what();
    }
    delivering = false;
}

void RemoteChatBridge::handleLine(const std::string& line)
{
    List<std::string> fields;
    splitFields(line, fields);
    if (fields.isEmpty())
    {
        return;
    }
    const std::string& kind = fields[0];
    if (kind == "HELLO" && fields.count() >= 3)
    {
        try
        {
            meetPeer(fields[1], fields[2]);
        }
        catch (const AppException& problem)
        {
            note = problem.what();
        }
    }
    else if (kind == "MSG" && fields.count() >= 2)
    {
        receiveText(fields[1]);
    }
    else if (kind == "BYE")
    {
        link.close();
        announcedId = 0;
        note = remoteName + " disconnected";
    }
}

void RemoteChatBridge::tick()
{
    bool wasConnected = link.isConnected();
    link.poll();
    if (!link.isConnected())
    {
        if (wasConnected)
        {
            announcedId = 0;
        }
        return;
    }
    announce();
    std::string line;
    while (link.isConnected() && link.takeLine(line))
    {
        handleLine(line);
    }
}

bool RemoteChatBridge::isConnected() const
{
    return link.isConnected();
}

bool RemoteChatBridge::isWaiting() const
{
    return link.isListening() || link.isConnecting();
}

int RemoteChatBridge::getPeerId() const
{
    if (!link.isConnected())
    {
        return 0;
    }
    return peerId;
}

std::string RemoteChatBridge::statusText() const
{
    if (link.isConnected())
    {
        if (peerId != 0 && !remoteName.empty())
        {
            return "Connected to " + remoteName;
        }
        return "Connected - waiting for the other side to log in";
    }
    if (link.isListening())
    {
        return "Waiting for the other computer to join...";
    }
    if (link.isConnecting())
    {
        return "Connecting...";
    }
    if (!link.getError().empty())
    {
        return link.getError();
    }
    if (!note.empty())
    {
        return note;
    }
    return "Not connected";
}

void RemoteChatBridge::onEvent(const Event& event)
{
    if (delivering || event.getKind() != EventMessage || !link.isConnected())
    {
        return;
    }
    if (peerId == 0 || event.getTargetUserId() != peerId)
    {
        return;
    }
    Chat* chat = chats.findById(event.getTargetId());
    if (chat == nullptr || chat->messageCount() == 0)
    {
        return;
    }
    Message* last = chat->getMessage(chat->messageCount() - 1);
    if (last->getSenderId() == peerId)
    {
        return;
    }
    link.send("MSG\t" + escape(last->getPreview()));
}
