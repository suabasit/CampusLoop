#include "services/NetLink.h"
#include <chrono>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET RawSocket;
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
typedef int RawSocket;
#endif

namespace
{
    const unsigned long long noSocket = ~0ULL;
    const int stateIdle = 0;
    const int stateListening = 1;
    const int stateConnecting = 2;
    const int stateConnected = 3;
    const size_t inboxLimit = 1024 * 1024;
    const double connectTimeout = 10.0;

    double secondsNow()
    {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    RawSocket raw(unsigned long long value)
    {
        return static_cast<RawSocket>(value);
    }

    unsigned long long wrap(RawSocket value)
    {
#ifdef _WIN32
        if (value == INVALID_SOCKET)
        {
            return noSocket;
        }
#else
        if (value < 0)
        {
            return noSocket;
        }
#endif
        return static_cast<unsigned long long>(value);
    }

    void closeRaw(unsigned long long value)
    {
        if (value == noSocket)
        {
            return;
        }
#ifdef _WIN32
        closesocket(raw(value));
#else
        ::close(raw(value));
#endif
    }

    bool makeNonBlocking(unsigned long long value)
    {
#ifdef _WIN32
        u_long mode = 1;
        return ioctlsocket(raw(value), FIONBIO, &mode) == 0;
#else
        int flags = fcntl(raw(value), F_GETFL, 0);
        return fcntl(raw(value), F_SETFL, flags | O_NONBLOCK) == 0;
#endif
    }

    bool wouldBlock()
    {
#ifdef _WIN32
        int code = WSAGetLastError();
        return code == WSAEWOULDBLOCK || code == WSAEINPROGRESS;
#else
        return errno == EWOULDBLOCK || errno == EAGAIN || errno == EINPROGRESS;
#endif
    }
}

NetLink::NetLink()
    : listener(noSocket), peer(noSocket), state(stateIdle), connectStarted(0.0), inbox(""), outbox(""), lastError("")
{
}

NetLink::~NetLink()
{
    close();
}

bool NetLink::startup()
{
#ifdef _WIN32
    static bool started = false;
    if (!started)
    {
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        {
            return false;
        }
        started = true;
    }
#endif
    return true;
}

void NetLink::fail(const std::string& reason)
{
    close();
    lastError = reason;
}

bool NetLink::listen(int port)
{
    close();
    lastError = "";
    if (!startup())
    {
        lastError = "Networking could not start";
        return false;
    }
    listener = wrap(socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    if (listener == noSocket)
    {
        lastError = "Could not open a network socket";
        return false;
    }
    int reuse = 1;
    setsockopt(raw(listener), SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(static_cast<unsigned short>(port));
    for (int i = 0; i < 8; i++)
    {
        address.sin_zero[i] = 0;
    }
    if (bind(raw(listener), reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0)
    {
        fail("Port " + std::to_string(port) + " is already in use");
        return false;
    }
    if (::listen(raw(listener), 1) != 0 || !makeNonBlocking(listener))
    {
        fail("Could not wait for a connection");
        return false;
    }
    state = stateListening;
    return true;
}

bool NetLink::connectTo(const std::string& host, int port)
{
    close();
    lastError = "";
    if (!startup())
    {
        lastError = "Networking could not start";
        return false;
    }
    addrinfo hints;
    hints.ai_flags = 0;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_addrlen = 0;
    hints.ai_canonname = nullptr;
    hints.ai_addr = nullptr;
    hints.ai_next = nullptr;
    addrinfo* found = nullptr;
    if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &found) != 0 || found == nullptr)
    {
        lastError = "Could not find the computer " + host;
        return false;
    }
    peer = wrap(socket(found->ai_family, found->ai_socktype, found->ai_protocol));
    if (peer == noSocket || !makeNonBlocking(peer))
    {
        freeaddrinfo(found);
        fail("Could not open a network socket");
        return false;
    }
    int result = ::connect(raw(peer), found->ai_addr, static_cast<int>(found->ai_addrlen));
    freeaddrinfo(found);
    if (result != 0 && !wouldBlock())
    {
        fail("Could not reach " + host);
        return false;
    }
    state = stateConnecting;
    connectStarted = secondsNow();
    return true;
}

void NetLink::pollListening()
{
    RawSocket accepted = accept(raw(listener), nullptr, nullptr);
    unsigned long long client = wrap(accepted);
    if (client == noSocket)
    {
        return;
    }
    makeNonBlocking(client);
    closeRaw(listener);
    listener = noSocket;
    peer = client;
    state = stateConnected;
}

void NetLink::pollConnecting()
{
    fd_set writable;
    fd_set broken;
    FD_ZERO(&writable);
    FD_ZERO(&broken);
    FD_SET(raw(peer), &writable);
    FD_SET(raw(peer), &broken);
    timeval wait;
    wait.tv_sec = 0;
    wait.tv_usec = 0;
    int ready = select(static_cast<int>(raw(peer)) + 1, nullptr, &writable, &broken, &wait);
    if (ready > 0 && FD_ISSET(raw(peer), &broken))
    {
        fail("The other computer refused the connection");
        return;
    }
    if (ready > 0 && FD_ISSET(raw(peer), &writable))
    {
        int problem = 0;
#ifdef _WIN32
        int length = sizeof(problem);
#else
        socklen_t length = sizeof(problem);
#endif
        getsockopt(raw(peer), SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&problem), &length);
        if (problem != 0)
        {
            fail("The other computer refused the connection");
            return;
        }
        state = stateConnected;
        return;
    }
    if (secondsNow() - connectStarted > connectTimeout)
    {
        fail("No answer from the other computer");
    }
}

void NetLink::pollConnected()
{
    while (!outbox.empty())
    {
        int sent = ::send(raw(peer), outbox.data(), static_cast<int>(outbox.length()), 0);
        if (sent > 0)
        {
            outbox.erase(0, static_cast<size_t>(sent));
            continue;
        }
        if (sent < 0 && wouldBlock())
        {
            break;
        }
        fail("The connection was lost");
        return;
    }

    char buffer[4096];
    while (true)
    {
        int received = recv(raw(peer), buffer, sizeof(buffer), 0);
        if (received > 0)
        {
            inbox.append(buffer, static_cast<size_t>(received));
            if (inbox.length() > inboxLimit)
            {
                fail("The other computer sent too much data");
                return;
            }
            continue;
        }
        if (received == 0)
        {
            fail("The other computer disconnected");
            return;
        }
        if (wouldBlock())
        {
            return;
        }
        fail("The connection was lost");
        return;
    }
}

void NetLink::poll()
{
    if (state == stateListening)
    {
        pollListening();
    }
    else if (state == stateConnecting)
    {
        pollConnecting();
    }
    if (state == stateConnected)
    {
        pollConnected();
    }
}

bool NetLink::send(const std::string& line)
{
    if (state != stateConnected)
    {
        return false;
    }
    outbox += line;
    outbox += '\n';
    pollConnected();
    return state == stateConnected;
}

bool NetLink::takeLine(std::string& line)
{
    size_t end = inbox.find('\n');
    if (end == std::string::npos)
    {
        return false;
    }
    line = inbox.substr(0, end);
    inbox.erase(0, end + 1);
    if (!line.empty() && line[line.length() - 1] == '\r')
    {
        line.pop_back();
    }
    return true;
}

void NetLink::close()
{
    closeRaw(peer);
    closeRaw(listener);
    peer = noSocket;
    listener = noSocket;
    state = stateIdle;
    inbox = "";
    outbox = "";
}

bool NetLink::isIdle() const
{
    return state == stateIdle;
}

bool NetLink::isListening() const
{
    return state == stateListening;
}

bool NetLink::isConnecting() const
{
    return state == stateConnecting;
}

bool NetLink::isConnected() const
{
    return state == stateConnected;
}

const std::string& NetLink::getError() const
{
    return lastError;
}

void NetLink::localAddresses(List<std::string>& result)
{
    if (!startup())
    {
        return;
    }
    char name[256];
    if (gethostname(name, sizeof(name)) != 0)
    {
        return;
    }
    addrinfo hints;
    hints.ai_flags = 0;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = 0;
    hints.ai_addrlen = 0;
    hints.ai_canonname = nullptr;
    hints.ai_addr = nullptr;
    hints.ai_next = nullptr;
    addrinfo* found = nullptr;
    if (getaddrinfo(name, nullptr, &hints, &found) != 0)
    {
        return;
    }
    for (addrinfo* item = found; item != nullptr; item = item->ai_next)
    {
        char text[64];
        sockaddr_in* address = reinterpret_cast<sockaddr_in*>(item->ai_addr);
        if (inet_ntop(AF_INET, &address->sin_addr, text, sizeof(text)) != nullptr)
        {
            std::string value = text;
            if (value != "127.0.0.1" && !result.contains(value))
            {
                result.add(value);
            }
        }
    }
    freeaddrinfo(found);
}
