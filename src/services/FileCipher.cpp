#include "services/FileCipher.h"
#include "services/FileManager.h"
#include "core/Exceptions.h"
#include <sodium.h>
#include <fstream>
#include <sstream>

namespace
{
    const std::string fileMagic = "FTGX";
    const std::string keyMagic = "FTGK";
    const char formatVersion = 1;
    const std::string keyFile = "cipher_key.dat";
}

std::string FileCipher::key = "";
bool FileCipher::keyReady = false;

void FileCipher::ready()
{
    if (sodium_init() < 0)
    {
        throw FileException("The security library could not start");
    }
    if (!keyReady)
    {
        loadKey();
    }
}

void FileCipher::loadKey()
{
    std::string stored = "";
    if (FileManager::exists(keyFile))
    {
        std::ifstream in(FileManager::path(keyFile), std::ios::binary);
        std::ostringstream all;
        all << in.rdbuf();
        stored = all.str();
        if (stored.length() != keyMagic.length() + crypto_secretbox_KEYBYTES || stored.compare(0, keyMagic.length(), keyMagic) != 0)
        {
            throw FileException("The data key file is damaged");
        }
        key = stored.substr(keyMagic.length());
        keyReady = true;
        return;
    }

    key.assign(crypto_secretbox_KEYBYTES, '\0');
    randombytes_buf(&key[0], key.length());
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::path(keyFile), std::ios::binary | std::ios::trunc);
    if (!out)
    {
        throw FileException("Could not create the data key file");
    }
    out.write(keyMagic.data(), static_cast<std::streamsize>(keyMagic.length()));
    out.write(key.data(), static_cast<std::streamsize>(key.length()));
    out.close();
    keyReady = true;
}

bool FileCipher::isEncrypted(const std::string& bytes)
{
    return bytes.length() >= fileMagic.length() && bytes.compare(0, fileMagic.length(), fileMagic) == 0;
}

std::string FileCipher::encrypt(const std::string& plain)
{
    ready();
    std::string nonce(crypto_secretbox_NONCEBYTES, '\0');
    randombytes_buf(&nonce[0], nonce.length());

    std::string sealed(plain.length() + crypto_secretbox_MACBYTES, '\0');
    const unsigned char* message = reinterpret_cast<const unsigned char*>(plain.data());
    unsigned char* target = reinterpret_cast<unsigned char*>(&sealed[0]);
    const unsigned char* nonceBytes = reinterpret_cast<const unsigned char*>(nonce.data());
    const unsigned char* keyBytes = reinterpret_cast<const unsigned char*>(key.data());
    if (crypto_secretbox_easy(target, message, plain.length(), nonceBytes, keyBytes) != 0)
    {
        throw FileException("Could not encrypt the data");
    }

    std::string result = fileMagic;
    result += formatVersion;
    result += nonce;
    result += sealed;
    return result;
}

std::string FileCipher::decrypt(const std::string& sealed, const std::string& fileName)
{
    ready();
    size_t headerLength = fileMagic.length() + 1 + crypto_secretbox_NONCEBYTES;
    if (!isEncrypted(sealed) || sealed.length() < headerLength + crypto_secretbox_MACBYTES)
    {
        throw FileException(fileName + " is damaged");
    }
    if (sealed[fileMagic.length()] != formatVersion)
    {
        throw FileException(fileName + " uses an unknown encryption version");
    }
    const unsigned char* nonceBytes = reinterpret_cast<const unsigned char*>(sealed.data() + fileMagic.length() + 1);
    const unsigned char* box = reinterpret_cast<const unsigned char*>(sealed.data() + headerLength);
    size_t boxLength = sealed.length() - headerLength;

    std::string plain(boxLength - crypto_secretbox_MACBYTES, '\0');
    unsigned char* target = nullptr;
    unsigned char spare = 0;
    if (plain.empty())
    {
        target = &spare;
    }
    else
    {
        target = reinterpret_cast<unsigned char*>(&plain[0]);
    }
    const unsigned char* keyBytes = reinterpret_cast<const unsigned char*>(key.data());
    if (crypto_secretbox_open_easy(target, box, boxLength, nonceBytes, keyBytes) != 0)
    {
        throw FileException(fileName + " could not be decrypted. It was changed or the data key does not match");
    }
    return plain;
}
