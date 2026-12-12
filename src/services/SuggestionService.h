#pragma once
#include "core/List.h"
#include "services/UserManager.h"
#include "services/VisibilityService.h"

class SuggestionService
{
private:
    static constexpr int maxSuggestions = 5;

    const UserManager& users;
    const VisibilityService& rules;

    bool isCandidate(int viewerId, int candidateId) const;

public:
    SuggestionService(const UserManager& userManager, const VisibilityService& visibility);

    void collectFor(int viewerId, List<int>& result, List<int>& mutualCounts) const;
};