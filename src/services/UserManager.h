#pragma once
#include <string>
#include "core/List.h"
#include "core/StudentId.h"
#include "models/Account.h"
#include "models/Student.h"
#include "models/Follow.h"

class UserManager
{
private:
    List<Account*> accounts;
    List<Follow*> follows;
    bool changed;

    UserManager(const UserManager& other) = delete;
    UserManager& operator=(const UserManager& other) = delete;

    void clearAll();
    int findFollowIndex(int followerId, int followeeId) const;
    void loadAccounts();
    void loadFollows();
    void saveAccounts() const;
    void saveFollows() const;
    void saveIndex() const;

public:
    UserManager();
    ~UserManager();

    void load();
    void save();
    void saveIfChanged();
    void markChanged();

    int count() const;
    Account* at(int index) const;
    Account* findById(int id) const;
    Account* findByUsername(const std::string& username) const;
    Account* findByStudentId(const StudentId& studentId) const;

    Student* signUpStudent(const std::string& username, const std::string& displayName, const std::string& password, const StudentId& studentId);
    Account* addAccount(Account* account);
    Account* login(const std::string& username, const std::string& password) const;
    bool removeAccount(int id);

    FollowStatus follow(int followerId, int followeeId);
    bool unfollow(int followerId, int followeeId);
    void acceptRequest(int followerId, int followeeId);
    void declineRequest(int followerId, int followeeId);

    bool isFollowing(int followerId, int followeeId) const;
    bool hasPendingRequest(int followerId, int followeeId) const;
    int followerCount(int id) const;
    int followingCount(int id) const;
    void getFollowers(int id, List<int>& result) const;
    void getFollowing(int id, List<int>& result) const;
    void getPendingRequestsFor(int id, List<int>& result) const;
};