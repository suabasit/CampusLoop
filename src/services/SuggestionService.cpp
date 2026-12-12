#include "services/SuggestionService.h"
#include "models/Bot.h"
#include "models/PeerAccount.h"

SuggestionService::SuggestionService(const UserManager& userManager, const VisibilityService& visibility)
    : users(userManager), rules(visibility)
{
}

bool SuggestionService::isCandidate(int viewerId, int candidateId) const
{
    if (candidateId == viewerId)
    {
        return false;
    }
    Account* candidate = users.findById(candidateId);
    if (candidate == nullptr)
    {
        return false;
    }
    if (dynamic_cast<Bot*>(candidate) != nullptr || dynamic_cast<PeerAccount*>(candidate) != nullptr)
    {
        return false;
    }
    if (users.isFollowing(viewerId, candidateId) || users.hasPendingRequest(viewerId, candidateId))
    {
        return false;
    }
    if (!rules.canSeePerson(viewerId, candidateId))
    {
        return false;
    }
    return true;
}

void SuggestionService::collectFor(int viewerId, List<int>& result, List<int>& mutualCounts) const
{
    List<int> following;
    users.getFollowing(viewerId, following);

    List<int> candidates;
    List<int> scores;
    for (int i = 0; i < following.count(); i++)
    {
        List<int> theirFollowing;
        users.getFollowing(following[i], theirFollowing);
        for (int j = 0; j < theirFollowing.count(); j++)
        {
            int candidateId = theirFollowing[j];
            if (!isCandidate(viewerId, candidateId))
            {
                continue;
            }
            int index = candidates.indexOf(candidateId);
            if (index == -1)
            {
                candidates.add(candidateId);
                scores.add(1);
            }
            else
            {
                scores[index] = scores[index] + 1;
            }
        }
    }

    for (int i = 1; i < candidates.count(); i++)
    {
        int id = candidates[i];
        int score = scores[i];
        int j = i - 1;
        while (j >= 0 && (scores[j] < score || (scores[j] == score && users.followerCount(candidates[j]) < users.followerCount(id))))
        {
            candidates[j + 1] = candidates[j];
            scores[j + 1] = scores[j];
            j--;
        }
        candidates[j + 1] = id;
        scores[j + 1] = score;
    }

    for (int i = 0; i < candidates.count() && i < maxSuggestions; i++)
    {
        result.add(candidates[i]);
        mutualCounts.add(scores[i]);
    }
}