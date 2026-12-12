#include "core/PasswordHasher.h"
#include "core/Exceptions.h"
#include <sodium.h>

namespace
{
    const unsigned long long opsLimit = 2;
    const size_t memLimit = 19 * 1024 * 1024;
}

void PasswordHasher::ready()
{
    if (sodium_init() < 0)
    {
        throw FileException("The security library could not start");
    }
}

std::string PasswordHasher::hash(const std::string& password)
{
    ready();
    char result[crypto_pwhash_STRBYTES];
    int status = crypto_pwhash_str(result, password.c_str(), password.length(), opsLimit, memLimit);
    if (status != 0)
    {
        throw ValidationException("Not enough memory to protect the password");
    }
    return std::string(result);
}

bool PasswordHasher::verify(const std::string& stored, const std::string& password)
{
    if (!isStrong(stored))
    {
        return false;
    }
    ready();
    return crypto_pwhash_str_verify(stored.c_str(), password.c_str(), password.length()) == 0;
}

bool PasswordHasher::isStrong(const std::string& stored)
{
    return stored.rfind("$argon2", 0) == 0;
}

bool PasswordHasher::needsRehash(const std::string& stored)
{
    if (!isStrong(stored))
    {
        return true;
    }
    ready();
    return crypto_pwhash_str_needs_rehash(stored.c_str(), opsLimit, memLimit) != 0;
}

std::string PasswordHasher::libraryVersion()
{
    return std::string(sodium_version_string());
}
