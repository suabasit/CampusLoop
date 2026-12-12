#pragma once
#include <string>
#include "core/List.h"
#include "core/EventListener.h"
#include "services/Config.h"

class DigestListener : public EventListener
{
private:
    const Config& config;
    List<int> users;
    List<int> likes;
    List<int> comments;
    List<int> follows;
    List<int> messages;

    DigestListener(const DigestListener& other) = delete;
    DigestListener& operator=(const DigestListener& other) = delete;

    int slotFor(int userId);
    static std::string part(int count, const std::string& one, const std::string& many);

public:
    explicit DigestListener(const Config& settings);

    void onEvent(const Event& event) override;
    bool takeDigest(int userId, std::string& text);
};
