#pragma once
#include <string>

// Ready-made accounts for trying the app without signing up.
// They hold sample data only, so their passwords are public on purpose.
struct DemoAccount
{
    std::string role;
    std::string username;
    std::string password;
};

class DemoAccounts
{
public:
    static constexpr int count = 4;
    static const DemoAccount& at(int index);
};
