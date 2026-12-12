#include "services/ExportService.h"
#include "services/AchievementService.h"
#include "services/ProfileSummary.h"
#include "services/FileManager.h"
#include "core/Exceptions.h"
#include <fstream>

std::string ExportService::exportProfile(const UserManager& users, const PostManager& posts, const VisibilityService& rules, int userId)
{
    Account* account = users.findById(userId);
    if (account == nullptr)
    {
        throw ValidationException("That account does not exist");
    }

    List<Post*> all;
    posts.collectByAuthor(userId, all);
    int postTotal = 0;
    for (int i = 0; i < all.count(); i++)
    {
        if (!rules.isGroupPost(*all[i]))
        {
            postTotal++;
        }
    }

    AchievementService stats(posts, users);
    List<const Badge*> earned;
    stats.collectEarned(userId, earned);
    List<std::string> names;
    for (int i = 0; i < earned.count(); i++)
    {
        names.add(earned[i]->name());
    }

    ProfileSummary summary(*account, postTotal, users.followerCount(userId), users.followingCount(userId), stats.streakFor(userId), names);

    std::string name = "export_" + account->getUsername() + ".txt";
    FileManager::ensureDataFolder();
    std::ofstream out(FileManager::tempPath(name));
    if (!out)
    {
        throw FileException("Could not open " + name + " for saving");
    }
    out << summary;
    out.close();
    FileManager::commit(name);
    return name;
}