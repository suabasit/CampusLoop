#pragma once
#include <string>
#include "core/List.h"
#include "models/Report.h"
#include "services/PostManager.h"

class ReportManager
{
private:
    List<Report*> reports;
    bool changed;

    ReportManager(const ReportManager& other) = delete;
    ReportManager& operator=(const ReportManager& other) = delete;

    void clearAll();
    int findIndex(int postId, int reporterId) const;

public:
    ReportManager();
    ~ReportManager();

    void load();
    void save();
    void saveIfChanged();

    int count() const;
    const Report& at(int index) const;
    int countForPost(int postId) const;

    void add(int postId, int reporterId, const std::string& reason);
    bool dismiss(int postId, int reporterId);
    void removeByReporter(int userId);
    void pruneMissingPosts(const PostManager& posts);
};