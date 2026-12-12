#include "core/Hasher.h"

std::string Hasher::hash(const std::string& password, const std::string& salt)
{
    std::string mixed = salt + ":" + password;
    unsigned long long state = 1469598103934665603ULL;

    for (int round = 0; round < 1000; round++)
    {
        for (size_t i = 0; i < mixed.length(); i++)
        {
            state = state ^ static_cast<unsigned char>(mixed[i]);
            state = state * 1099511628211ULL;
        }
        state = state ^ static_cast<unsigned long long>(round);
    }

    const char* digits = "0123456789abcdef";
    std::string result(16, '0');
    for (int i = 15; i >= 0; i--)
    {
        result[i] = digits[state & 15ULL];
        state = state >> 4;
    }
    return result;
}