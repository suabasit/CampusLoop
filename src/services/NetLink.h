#pragma once
#include <string>
#include "core/List.h"

class NetLink
{
private:
    unsigned long long listener;
    unsigned long long peer;
    int state;
    double connectStarted;
    std::string inbox;
    std::string outbox;
    std::string lastError;

    NetLink(const NetLink& other) = delete;
    NetLink& operator=(const NetLink& other) = delete;

    static bool startup();
    void fail(const std::string& reason);
    void pollListening();
    void pollConnecting();
    void pollConnected();

public:
    static const int defaultPort = 5050;

    NetLink();
    ~NetLink();

    bool listen(int port);
    bool connectTo(const std::string& host, int port);
    void poll();
    bool send(const std::string& line);
    bool takeLine(std::string& line);
    void close();

    bool isIdle() const;
    bool isListening() const;
    bool isConnecting() const;
    bool isConnected() const;
    const std::string& getError() const;

    static void localAddresses(List<std::string>& result);
};
