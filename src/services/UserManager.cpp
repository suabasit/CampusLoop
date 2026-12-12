#include "services/UserManager.h"
#include "services/FileManager.h"
#include "models/AccountFactory.h"
#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"
#include <fstream>
#include <sstream>

namespace
{
    const int fileVersion = 1;
    const unsigned char followTag = 1;
}

UserManager::UserManager()
    : changed(false)
{
}

UserManager::~UserManager()
{
    clearAll();
}

void UserManager::clearAll()
{
    for (int i = 0; i < accounts.count(); i++)
    {
        delete accounts[i];
    }
    accounts.clear();

    for (int i = 0; i < follows.count(); i++)
    {
        delete follows[i];
    }
    follows.clear();
}

int UserManager::findFollowIndex(int followerId, int followeeId) const
{
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFollowerId() == followerId && follows[i]->getFolloweeId() == followeeId)
        {
            return i;
        }
    }
    return -1;
}

void UserManager::load()
{
    clearAll();
    if (FileManager::exists("users.dat"))
    {
        loadAccounts();
    }
    if (FileManager::exists("follows.dat"))
    {
        loadFollows();
    }
    changed = false;
}

void UserManager::loadAccounts()
{
    std::string bytes = FileManager::readData("users.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open users.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("users.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        Account* account = AccountFactory::create(tag);
        try
        {
            std::istringstream stream(block, std::ios::binary);
            account->read(stream);
        }
        catch (...)
        {
            delete account;
            throw;
        }
        accounts.add(account);
    }
}

void UserManager::loadFollows()
{
    std::string bytes = FileManager::readData("follows.dat");
    std::istringstream in(bytes, std::ios::binary);
    if (!in)
    {
        throw FileException("Could not open follows.dat");
    }
    int version = 0;
    int total = 0;
    BinaryIO::readHeader(in, version, total);
    if (version != fileVersion)
    {
        throw FileException("follows.dat has an unknown version");
    }
    for (int i = 0; i < total; i++)
    {
        std::string block;
        unsigned char tag = BinaryIO::readRecord(in, block);
        if (tag != followTag)
        {
            throw FileException("follows.dat contains an unknown record");
        }
        Follow* item = new Follow();
        try
        {
            std::istringstream stream(block, std::ios::binary);
            item->read(stream);
        }
        catch (...)
        {
            delete item;
            throw;
        }
        follows.add(item);
    }
}

void UserManager::save()
{
    FileManager::ensureDataFolder();
    saveAccounts();
    saveFollows();
    saveIndex();
    changed = false;
}

void UserManager::saveAccounts() const
{
    std::ofstream out(FileManager::tempPath("users.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open users.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, accounts.count());
    for (int i = 0; i < accounts.count(); i++)
    {
        BinaryIO::writeRecord(out, accounts[i]->getTypeTag(), *accounts[i]);
    }
    out.close();
    FileManager::commit("users.dat");
}

void UserManager::saveFollows() const
{
    std::ofstream out(FileManager::tempPath("follows.dat"), std::ios::binary);
    if (!out)
    {
        throw FileException("Could not open follows.dat for saving");
    }
    BinaryIO::writeHeader(out, fileVersion, follows.count());
    for (int i = 0; i < follows.count(); i++)
    {
        BinaryIO::writeRecord(out, followTag, *follows[i]);
    }
    out.close();
    FileManager::commit("follows.dat");
}

void UserManager::saveIndex() const
{
    std::ofstream out(FileManager::tempPath("users_index.txt"));
    if (!out)
    {
        throw FileException("Could not open users_index.txt for saving");
    }
    for (int i = 0; i < accounts.count(); i++)
    {
        out << *accounts[i] << "\n";
    }
    out.close();
    FileManager::commit("users_index.txt");
}

void UserManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

void UserManager::markChanged()
{
    changed = true;
}

int UserManager::count() const
{
    return accounts.count();
}

Account* UserManager::at(int index) const
{
    return accounts[index];
}

Account* UserManager::findById(int id) const
{
    for (int i = 0; i < accounts.count(); i++)
    {
        if (accounts[i]->getId() == id)
        {
            return accounts[i];
        }
    }
    return nullptr;
}

Account* UserManager::findByUsername(const std::string& username) const
{
    std::string wanted = TextParser::toLower(username);
    for (int i = 0; i < accounts.count(); i++)
    {
        if (accounts[i]->getUsername() == wanted)
        {
            return accounts[i];
        }
    }
    return nullptr;
}

Account* UserManager::findByStudentId(const StudentId& studentId) const
{
    if (studentId.isEmpty())
    {
        return nullptr;
    }
    for (int i = 0; i < accounts.count(); i++)
    {
        if (accounts[i]->getIdentifier() == studentId.getValue())
        {
            return accounts[i];
        }
    }
    return nullptr;
}

Student* UserManager::signUpStudent(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& studentId)
{
    if (findByUsername(username) != nullptr)
    {
        throw ValidationException("Username is already taken");
    }
    if (findByStudentId(studentId) != nullptr)
    {
        throw ValidationException("Student ID is already registered");
    }
    Student* student = new Student(username, displayName, password, studentId);
    accounts.add(student);
    changed = true;
    return student;
}

Account* UserManager::addAccount(Account* account)
{
    if (account == nullptr)
    {
        throw ValidationException("There is no account to add");
    }
    if (findByUsername(account->getUsername()) != nullptr)
    {
        throw ValidationException("Username is already taken");
    }
    accounts.add(account);
    changed = true;
    return account;
}

Account* UserManager::login(const std::string& username, const std::string& password) const
{
    Account* account = findByUsername(username);
    if (account == nullptr)
    {
        throw ValidationException("Wrong username or password");
    }
    if (!account->checkPassword(password))
    {
        throw ValidationException("Wrong username or password");
    }
    return account;
}

bool UserManager::removeAccount(int id)
{
    int index = -1;
    for (int i = 0; i < accounts.count(); i++)
    {
        if (accounts[i]->getId() == id)
        {
            index = i;
        }
    }
    if (index == -1)
    {
        return false;
    }

    for (int i = follows.count() - 1; i >= 0; i--)
    {
        if (follows[i]->getFollowerId() == id || follows[i]->getFolloweeId() == id)
        {
            delete follows[i];
            follows.removeAt(i);
        }
    }

    delete accounts[index];
    accounts.removeAt(index);
    changed = true;
    return true;
}

FollowStatus UserManager::follow(int followerId, int followeeId)
{
    Account* follower = findById(followerId);
    Account* followee = findById(followeeId);
    if (follower == nullptr || followee == nullptr)
    {
        throw ValidationException("That account does not exist");
    }

    int existing = findFollowIndex(followerId, followeeId);
    if (existing != -1)
    {
        if (follows[existing]->isAccepted())
        {
            throw ValidationException("You already follow this account");
        }
        if (follows[existing]->isPending())
        {
            throw ValidationException("Your request is already waiting");
        }
        delete follows[existing];
        follows.removeAt(existing);
    }

    Follow* item = new Follow(followerId, followeeId, followee->isPrivate());
    follows.add(item);
    changed = true;
    return item->getStatus();
}

bool UserManager::unfollow(int followerId, int followeeId)
{
    int index = findFollowIndex(followerId, followeeId);
    if (index == -1)
    {
        return false;
    }
    delete follows[index];
    follows.removeAt(index);
    changed = true;
    return true;
}

void UserManager::acceptRequest(int followerId, int followeeId)
{
    int index = findFollowIndex(followerId, followeeId);
    if (index == -1)
    {
        throw ValidationException("There is no such request");
    }
    follows[index]->accept();
    changed = true;
}

void UserManager::declineRequest(int followerId, int followeeId)
{
    int index = findFollowIndex(followerId, followeeId);
    if (index == -1)
    {
        throw ValidationException("There is no such request");
    }
    follows[index]->decline();
    changed = true;
}

bool UserManager::isFollowing(int followerId, int followeeId) const
{
    int index = findFollowIndex(followerId, followeeId);
    if (index == -1)
    {
        return false;
    }
    return follows[index]->isAccepted();
}

bool UserManager::hasPendingRequest(int followerId, int followeeId) const
{
    int index = findFollowIndex(followerId, followeeId);
    if (index == -1)
    {
        return false;
    }
    return follows[index]->isPending();
}

int UserManager::followerCount(int id) const
{
    int total = 0;
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFolloweeId() == id && follows[i]->isAccepted())
        {
            total++;
        }
    }
    return total;
}

int UserManager::followingCount(int id) const
{
    int total = 0;
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFollowerId() == id && follows[i]->isAccepted())
        {
            total++;
        }
    }
    return total;
}

void UserManager::getFollowers(int id, List<int>& result) const
{
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFolloweeId() == id && follows[i]->isAccepted())
        {
            result.add(follows[i]->getFollowerId());
        }
    }
}

void UserManager::getFollowing(int id, List<int>& result) const
{
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFollowerId() == id && follows[i]->isAccepted())
        {
            result.add(follows[i]->getFolloweeId());
        }
    }
}

void UserManager::getPendingRequestsFor(int id, List<int>& result) const
{
    for (int i = 0; i < follows.count(); i++)
    {
        if (follows[i]->getFolloweeId() == id && follows[i]->isPending())
        {
            result.add(follows[i]->getFollowerId());
        }
    }
}