#include "services/ReportManager.h"
#include "services/FileManager.h"
#include "core/Exceptions.h"
#include "core/TextParser.h"
#include <fstream>
#include <sstream>

ReportManager::ReportManager()
    : changed(false)
{
}

ReportManager::~ReportManager()
{
    clearAll();
}

void ReportManager::clearAll()
{
    for (int i = 0; i < reports.count(); i++)
    {
        delete reports[i];
    }
    reports.clear();
}

int ReportManager::findIndex(int postId, int reporterId) const
{
    for (int i = 0; i < reports.count(); i++)
    {
        if (reports[i]->getPostId() == postId && reports[i]->getReporterId() == reporterId)
        {
            return i;
        }
    }
    return -1;
}

void ReportManager::load()
{
    clearAll();
    changed = false;
    if (!FileManager::exists("reports.txt"))
    {
        return;
    }
    std::ifstream in(FileManager::path("reports.txt"));
    if (!in)
    {
        throw FileException("Could not open reports.txt");
    }
    std::string line;
    while (std::getline(in, line))
    {
        if (TextParser::isBlank(line))
        {
            continue;
        }
        std::istringstream stream(line);
        Report* item = new Report();
        stream >> *item;
        if (stream.fail())
        {
            delete item;
            throw FileException("reports.txt contains a damaged line");
        }
        reports.add(item);
    }
}

void ReportManager::save()
{
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath("reports.txt"));
    if (!out)
    {
        throw FileException("Could not open reports.txt for saving");
    }
    for (int i = 0; i < reports.count(); i++)
    {
        out << *reports[i] << "\n";
    }
    out.close();
    FileManager::commit("reports.txt");
    changed = false;
}

void ReportManager::saveIfChanged()
{
    if (changed)
    {
        save();
    }
}

int ReportManager::count() const
{
    return reports.count();
}

const Report& ReportManager::at(int index) const
{
    return *reports[index];
}

int ReportManager::countForPost(int postId) const
{
    int total = 0;
    for (int i = 0; i < reports.count(); i++)
    {
        if (reports[i]->getPostId() == postId)
        {
            total++;
        }
    }
    return total;
}

void ReportManager::add(int postId, int reporterId, const std::string& reason)
{
    if (findIndex(postId, reporterId) != -1)
    {
        throw ValidationException("You already reported this post");
    }
    reports.add(new Report(postId, reporterId, reason));
    changed = true;
}

bool ReportManager::dismiss(int postId, int reporterId)
{
    int index = findIndex(postId, reporterId);
    if (index == -1)
    {
        return false;
    }
    delete reports[index];
    reports.removeAt(index);
    changed = true;
    return true;
}

void ReportManager::removeByReporter(int userId)
{
    for (int i = reports.count() - 1; i >= 0; i--)
    {
        if (reports[i]->getReporterId() == userId)
        {
            delete reports[i];
            reports.removeAt(i);
            changed = true;
        }
    }
}

void ReportManager::pruneMissingPosts(const PostManager& posts)
{
    for (int i = reports.count() - 1; i >= 0; i--)
    {
        if (posts.findById(reports[i]->getPostId()) == nullptr)
        {
            delete reports[i];
            reports.removeAt(i);
            changed = true;
        }
    }
}